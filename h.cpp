#include <iostream>
#include <unordered_map>
#include <list>
#include <mutex>   //  for thread-safety
#include <fstream> 
#include <string>

using namespace std;


class LRUCache
{
private:
    int capacity;
    list<int> keysList;
    unordered_map<int, pair<int, list<int>::iterator>> cacheMap;
    mutable mutex mtx; // Mutex member for thread safety

public:
    LRUCache(int cap) : capacity(cap) {}

    int get(int key)
    {
        lock_guard<mutex> lock(mtx); // thread-safe  ke liye locking

        auto it = cacheMap.find(key);
        if (it == cacheMap.end())
            return -1;

        // Move to front (Mark as MRU)
        keysList.erase(it->second.second);
        keysList.push_front(key);
        it->second.second = keysList.begin();

        return it->second.first;
    }

    void put(int key, int value)
    {
        lock_guard<mutex> lock(mtx); // thread-safe locking

        if (cacheMap.find(key) != cacheMap.end())
        {
            keysList.erase(cacheMap[key].second);
        }
        else if (cacheMap.size() >= capacity)
        {
            int lruKey = keysList.back();
            keysList.pop_back();
            cacheMap.erase(lruKey);
        }

        keysList.push_front(key);
        cacheMap[key] = {value, keysList.begin()};
    }

    // Save cache state to file
    void saveToFile(const string &filename) const
    {
        lock_guard<mutex> lock(mtx);
        ofstream file(filename);
        if (file.is_open())
        {
            file << capacity << "\n";
            for (auto it = keysList.rbegin(); it != keysList.rend(); ++it)
            {
                file << *it << " " << cacheMap.at(*it).first << "\n";
            }
            file.close();
        }
    }

  
    void loadFromFile(const string &filename)
    {
        lock_guard<mutex> lock(mtx);
        ifstream file(filename);
        if (file.is_open())
        {
            cacheMap.clear();
            keysList.clear();
            file >> capacity;
            int key, value;
            while (file >> key >> value)
            {
                keysList.push_front(key);
                cacheMap[key] = {value, keysList.begin()};
            }
            file.close();
        }
    }
};

int main()
{
    LRUCache cache(3);

    cache.put(1, 100);
    cache.put(2, 200);
    cache.put(3, 300);

    cout << "Cache test: Accessing key 1: " << cache.get(1) << endl;
    cache.saveToFile("cache_state.txt");

    return 0;
}