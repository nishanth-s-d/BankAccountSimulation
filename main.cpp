#include <iostream>      // For input-output operations (cout, endl)
#include <thread>        // For std::thread (multithreading)
#include <vector>        // For std::vector (to store multiple threads)
#include <memory>        // For std::shared_ptr and std::unique_ptr
#include <mutex>         // For std::mutex (synchronization)
#include <chrono>        // For std::chrono (thread sleep)


// --------------------- BankAccount CLASS ---------------------
class BankAccount {
private:
    int balance;          // Holds the current balance of the account
    std::mutex mtx;       // Mutex to protect balance from race conditions

public:
    // Constructor to initialize the account with an initial balance
    BankAccount(int initialBalance) : balance(initialBalance) {}

    // Method to deposit money into the account
    void deposit(int amount) {
        // Lock the mutex so that only one thread modifies balance at a time
        std::lock_guard<std::mutex> lock(mtx);
        balance += amount;  // Increase balance by amount
        std::cout << "[Deposit] +" << amount << " | Balance: " << balance << "\n";
    }

    // Method to withdraw money from the account
    void withdraw(int amount) {
        std::lock_guard<std::mutex> lock(mtx);  // Lock mutex for thread-safe access
        if (balance >= amount) {                // Check if enough balance exists
            balance -= amount;                  // Deduct amount
            std::cout << "[Withdraw] -" << amount << " | Balance: " << balance << "\n";
        } else {
            // If not enough balance, print error message
            std::cout << "[Withdraw] Failed - Insufficient balance!\n";
        }
    }

    // Method to safely get the current balance
    int getBalance() {
        std::lock_guard<std::mutex> lock(mtx);  // Lock to prevent race during read
        return balance;                         // Return current balance
    }
};


// --------------------- TransactionLogger CLASS ---------------------
class TransactionLogger {
public:
    // Simple log function to print messages with a [Logger] tag
    void log(const std::string& message) {
        std::cout << "[Logger] " << message << std::endl;
    }
};


// --------------------- THREAD FUNCTIONS ---------------------

// Task function for depositing money repeatedly
void depositTask(std::shared_ptr<BankAccount> account, int amount, int times) {
    for (int i = 0; i < times; ++i) {             // Repeat 'times' number of deposits
        account->deposit(amount);                // Call deposit on shared BankAccount
        std::this_thread::sleep_for(std::chrono::milliseconds(50));  // Small delay
    }
}

// Task function for withdrawing money repeatedly
void withdrawTask(std::shared_ptr<BankAccount> account, int amount, int times) {
    for (int i = 0; i < times; ++i) {             // Repeat 'times' number of withdrawals
        account->withdraw(amount);               // Call withdraw on shared BankAccount
        std::this_thread::sleep_for(std::chrono::milliseconds(80));  // Small delay
    }
}


// --------------------- MAIN FUNCTION ---------------------
int main() {
    // Create a unique_ptr for the TransactionLogger (only main owns it)
    std::unique_ptr<TransactionLogger> logger = std::make_unique<TransactionLogger>();

    // Use logger to print startup message
    logger->log("Starting Bank Account Simulation...");

    // Create a shared_ptr to BankAccount so multiple threads can access it
    std::shared_ptr<BankAccount> account = std::make_shared<BankAccount>(1000);
    // Initial balance is set to 1000

    // Vector to hold all threads
    std::vector<std::thread> threads;

    // Launch multiple deposit threads
    threads.emplace_back(depositTask, account, 100, 5);  // 5 deposits of ₹100
    threads.emplace_back(depositTask, account, 200, 3);  // 3 deposits of ₹200

    // Launch multiple withdraw threads
    threads.emplace_back(withdrawTask, account, 150, 4); // 4 withdrawals of ₹150
    threads.emplace_back(withdrawTask, account, 300, 2); // 2 withdrawals of ₹300

    // Wait for all threads to finish
    for (auto& t : threads) {
        t.join();   // Join ensures main waits for each thread to complete
    }

    // Log that all transactions are done
    logger->log("All transactions completed.");

    // Log the final account balance using getBalance()
    logger->log("Final Account Balance: " + std::to_string(account->getBalance()));

    return 0;  // End of program
}