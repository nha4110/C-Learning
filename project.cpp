#pragma once

#include <iostream>
#include <optional>

template <typename T>
class FlexStack {
private:
    /* --- DATA MEMBERS --- */
    
    T fDataPtr;
    size_t fTopIndex;
    size_t fMaxCapacity;

    /* --- PRIVATE ENGINE --- */

    // Method: change_size | Parameter: size_t aNewSize
    // Instructions: 
    // 1. Allocate new memory.
    // 2. Loop through and move items from fDataPtr to the new memory.
    // 3. Delete the old memory.
    // 4. Update the pointer, fTopIndex (if needed), and fMaxCapacity.
    
    void change_size(size_t aNewSize);

    // Method: grow_if_full
    // Instructions: If fTopIndex has reached fMaxCapacity, double the size.
    void grow_if_full();

    // Method: shrink_if_empty
    // Instructions: If fTopIndex is 1/4 of fMaxCapacity, halve the size.
    void shrink_if_empty();

public:
    /* --- CANONICAL METHODS --- */

    // Default Constructor
    // Instructions: Initialize fDataPtr to a new array of size 1. Set indices to 0.
    FlexStack();

    // Destructor
    // Instructions: Clean up the heap memory. Mark as noexcept.
    ~FlexStack() noexcept;

    // Disable Copying
    // Instructions: delete the Copy Constructor and Copy Assignment.


    /* --- STACK OPERATIONS --- */

    // Method: push | Parameter: const T& aItem
    // Instructions: Grow if needed, then place aItem at fTopIndex and increment.
    void push(const T& aItem);

    // Method: pop
    // Instructions: Decrement fTopIndex (if not 0) and check if you should shrink.
    void pop();

    // Method: peek
    // Instructions: Return the item at (fTopIndex - 1) using std::optional.
    std::optional<T> peek() const noexcept;
};