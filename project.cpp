/* * File: DefaultConstructorLab.cpp
 * Goal: Implement and understand the role of a Default Constructor 
 * in a resource-managing class.
 */

#include <iostream>
#include <string>

template <typename T>
class SmartBuffer {
private:
    T* fData;
    size_t fCapacity;
    size_t fCount;

public:
    // --- TASK 1: THE DEFAULT CONSTRUCTOR ---
    // 1. Name: SmartBuffer
    // 2. Use a Member Initialization List (the part after the colon ':')
    // 3. Set fData to a null pointer.
    // 4. Set fCapacity and fCount to zero.
    // 5. Mark it so it guarantees it won't throw exceptions.
    // WRITE YOUR CONSTRUCTOR BELOW:
    SmartBuffer::SmartBuffer(): 
    
    // --- TASK 2: UTILITY METHOD ---
    // Implement a simple function to check if the buffer is empty.
    // This helps verify if your constructor did its job.
    bool isEmpty() const {
        // Return true if fData is null AND count is 0
    }

    // --- TASK 3: DEBUG OUTPUT ---
    void printStatus() const {
        std::cout << "Buffer Status: " << (fData == nullptr ? "Unallocated" : "Allocated") << std::endl;
        std::cout << "Count: " << fCount << ", Capacity: " << fCapacity << std::endl;
    }
};

int main() {
    // --- TASK 4: INSTANTIATION ---
    // 1. Create an instance of SmartBuffer for integers named 'myBuffer'.
    // 2. Call printStatus() to see if your default values are correct.
    
    std::cout << "Testing Default Constructor..." << std::endl;

    // YOUR CODE HERE:

    return 0;
}