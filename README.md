# 🧵 Multithreading Bank Account Simulation (C++)

This mini project demonstrates **C++ multithreading** and **smart pointer usage** with a simple **Bank Account simulation**.  
Multiple threads perform deposit and withdrawal operations on a shared bank account while maintaining thread safety using `std::mutex`.

---

## 🚀 Features

- Uses **`std::shared_ptr`** to safely share the `BankAccount` object among multiple threads.  
- Uses **`std::unique_ptr`** for exclusive ownership of the `TransactionLogger`.  
- Demonstrates **thread synchronization** using `std::mutex` and `std::lock_guard`.  
- Simulates **parallel deposits and withdrawals** using `std::thread`.  
- Clean, modern **C++17/20** style with RAII-based resource management.

---

## 🧩 Technologies Used

- Language: **C++17**
- Libraries: `<thread>`, `<mutex>`, `<memory>`, `<vector>`, `<chrono>`

---

## 📂 Project Structure

