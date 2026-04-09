#pragma once
#include <iostream>
#include <optional>

template <typename T>
class DynamicSafe {
private:
    /* --- DATA MEMBERS --- */
    
    // Member: fElements | Type: T*
    // Purpose: The raw heap pointer for storage.

    // Member: fStartIndex | Type: size_t
    // Purpose: Index of the first item (where we 'remove').

    // Member: fNextIndex | Type: size_t
    // Purpose: Index where the next item will be 'added'.

    // Member: fCurrentCapacity | Type: size_t
    // Purpose: Total size of the heap array.


    /* --- PRIVATE ENGINE --- */

    // Method: resize_storage | Parameter: size_t aNewSize
    // Logic: 
    // 1. Create 'T* lNewData = new T[aNewSize]'.
    // 2. Count active items: 'size_t lCount = fNextIndex - fStartIndex'.
    // 3. Loop from 0 to lCount: 'lNewData[i] = fElements[fStartIndex + i]'.
    // 4. Delete old memory: 'delete[] fElements'.
    // 5. Update: fElements = lNewData, fCurrentCapacity = aNewSize.
    // 6. Reset Indices: fStartIndex = 0, fNextIndex = lCount.
    void resize_storage(size_t aNewSize);

    // Method: ensure_growth
    // Logic: If fNextIndex is equal to fCurrentCapacity, call resize_storage(fCurrentCapacity * 2).
    void ensure_growth();

    // Method: ensure_shrinkage
    // Logic: If (fNextIndex - fStartIndex) <= fCurrentCapacity / 4 and fCurrentCapacity > 1:
    //        call resize_storage(fCurrentCapacity / 2).
    void ensure_shrinkage();

public:
    /* --- CANONICAL --- */

    // Constructor: Initialize fElements(new T[1]), fStartIndex(0), fNextIndex(0), fCurrentCapacity(1).
    // Destructor: delete[] fElements (must be noexcept).
    // DELETE Copy Constructor and Copy Assignment.

    /* --- OPERATIONS --- */

    // Method: enqueue | Param: const T& aValue
    // Logic: 1. ensure_growth() | 2. fElements[fNextIndex] = aValue | 3. fNextIndex++.
    void enqueue(const T& aValue);

    // Method: dequeue
    // Logic: 1. If not empty (fStartIndex < fNextIndex), fStartIndex++ | 2. ensure_shrinkage().
    void dequeue();

    // Method: peek_front | Returns: std::optional<T>
    // Logic: If empty return nullopt, else return fElements[fStartIndex].
    std::optional<T> peek_front() const noexcept;
};