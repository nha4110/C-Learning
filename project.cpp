#pragma once

#include <iostream>
#include <optional>

template <typename T>
class SecureStorage {
private:
    /* --- DATA MEMBERS --- */
    
    // Member Name: fStore | Type: T*
    // Purpose: Pointer to the dynamic array on the HEAP.
    
    // Member Name: fCount | Type: size_t
    // Purpose: Tracks how many items are actually in the storage.
    
    // Member Name: fTotalSpace | Type: size_t
    // Purpose: Tracks the total capacity of the allocated array.


    /* --- PRIVATE ENGINE (The "Engine" logic) --- */

    // Method Name: adjust_memory | Parameter: size_t aNewCapacity
    // Logic: 
    // 1. Create a LOCAL temporary pointer (e.g., T* lTemp) and 'new' the aNewCapacity.
    // 2. Use a 'for' loop to copy everything from 'fStore' into 'lTemp'.
    // 3. 'delete[]' the old 'fStore'.
    // 4. Point 'fStore' to 'lTemp'.
    // 5. Update 'fTotalSpace' to 'aNewCapacity'.
    void adjust_memory(size_t aNewCapacity);

    // Method Name: verify_growth
    // Logic: If 'fCount' is equal to 'fTotalSpace', call 'adjust_memory' with double size.
    void verify_growth();

    // Method Name: verify_shrinkage
    // Logic: If 'fCount' is less than or equal to 'fTotalSpace' / 4, halve the size.
    void verify_shrinkage();


public:
    /* --- CANONICAL METHODS (Question 4c) --- */

    // Default Constructor
    // Logic: Initialize fStore to 'new T[1]', fCount to 0, fTotalSpace to 1.
    SecureStorage();

    // Destructor
    // Logic: 'delete[]' the fStore memory. Must be 'noexcept'.
    ~SecureStorage() noexcept;

    // Disable Copying
    // Logic: Use '= delete' for Copy Constructor and Copy Assignment.


    /* --- OPERATIONS --- */

    // Method Name: insert | Parameter: const T& aValue
    // Logic: 1. verify_growth() | 2. Put aValue at index fCount | 3. Increment fCount.
    void insert(const T& aValue);

    // Method Name: remove
    // Logic: 1. If fCount > 0, decrement fCount | 2. verify_shrinkage().
    void remove();

    // Method Name: retrieve | Returns: std::optional<T>
    // Logic: If empty, return nullopt. Otherwise, return the LAST item inserted (fCount - 1).
    std::optional<T> retrieve() const noexcept;
};