# 🚀 Persistent LRU Cache Engine

<p align="center">
  <img src="https://img.shields.io/badge/Language-C++11-blue.svg">
  <img src="https://img.shields.io/badge/Performance-O(1)-green.svg">
  <img src="https://img.shields.io/badge/ThreadSafe-Enabled-orange.svg">
</p>

A professional-grade, in-memory **LRU (Least Recently Used) Cache Engine** built in C++. This project was engineered to solve high-latency data retrieval challenges by providing O(1) performance while ensuring data durability through file-based persistence.

---

## 🛠 Key Engineering Highlights

### 1. High-Performance Data Access
*   **O(1) Efficiency**: Leveraged `std::unordered_map` for constant-time average access and `std::list` to maintain recency order.
*   **LRU Eviction Policy**: Automatically discards the least recently accessed items when capacity is reached.

### 2. Data Persistence (Disk I/O)
*   **State Serialization**: Custom `saveToFile` and `loadFromFile` routines using `<fstream>`. 
*   **Durability**: Ensures cache state is preserved across system reboots.

### 3. Thread-Safe Concurrency
*   **Race-Condition Prevention**: Utilizes `<mutex>` and `std::lock_guard` (RAII pattern) to ensure data integrity in multi-threaded environments.

---

## 💻 Technical Specifications

| Feature | Specification |
| :--- | :--- |
| **Language** | C++11 |
| **Concurrency** | `<mutex>`, `std::lock_guard` |
| **Data Structures** | Doubly Linked List, Hash Map |
| **Persistence** | File-based (fstream) |
| **Complexity** | O(1) for `get` and `put` |

---

## 🚀 How to Run

1. **Clone the repository:**
   
```bash
   git clone [https://github.com/your-username/Persistent-LRU-Cache-Engine.git](https://github.com/your-username/Persistent-LRU-Cache-Engine.git)
