#pragma once

#include <iostream>
#include <optional>

template <typename T>
class ElasticBuffer {
private:
    /* * DATA MEMBERS (The storage)
     */
    
    // Name: fRawPtr | Type: T*
    // Purpose: The heap memory address.
    T* fRawPtr;

    // Name: fStart | Type: size_t
    // Purpose: The beginning of active data.
    size_t fStart;

    // Name: fEnd | Type: size_t
    // Purpose: The first empty spot after the data.
    size_t fEnd;

    // Name: fCapacity | Type: size_t
    // Purpose: Total slots in the heap array.
    size_t fCapacity;

    /* * PRIVATE LOGIC (The Engine)
     */

    // Name: reallocate | Params: size_t aNewCap
    // Logic: 1. new T[aNewCap] | 2. Copy Loop | 3. delete[] old | 4. Update
    void reallocate(size_t aNewCap) {
        T* lBuffer = new T[aNewCap];
        size_t lLength = fEnd - fStart;
        
        for (size_t i = 0; i < lLength; i++) {
            lBuffer[i] = fRawPtr[fStart + i];
        }
        
        delete[] fRawPtr;
        fRawPtr = lBuffer;
        fCapacity = aNewCap;
        fStart = 0;
        fEnd = lLength;
    }

    // Name: check_grow
    // Logic: If fEnd hits fCapacity, reallocate(fCapacity * 2)
    void check_grow() {
        if (fEnd >= fCapacity) {
            reallocate(fCapacity * 2);
        }
    }

    // Name: check_shrink
    // Logic: If using < 1/4 of capacity, reallocate(fCapacity / 2)
    void check_shrink() {
        size_t lUsed = fEnd - fStart;
        if (fCapacity > 1 && lUsed <= fCapacity / 4) {
            reallocate(fCapacity / 2);
        }
    }

public:
    /* * CANONICAL METHODS (Question 4c)
     */

    // Default Constructor: Setup initial state (Heap birth)
    ElasticBuffer() : 
        fRawPtr(new T[1]), fStart(0), fEnd(0), fCapacity(1) {}

    // Destructor: Clean up the heap (Heap death)
    ~ElasticBuffer() noexcept {
        delete[] fRawPtr;
    }

    /* * OPERATIONS (The Interface)
     */

    // Add item (Push): Calls check_grow then adds data
    void push(const T& aValue) {
        check_grow();
        fRawPtr[fEnd] = aValue;
        fEnd++;
    }

    // Remove item (Pop): Moves fStart forward then calls check_shrink
    void pop() {
        if (fStart < fEnd) {
            fStart++;
            check_shrink();
        }
    }

    // Peek item: Returns the value at fStart using std::optional
    std::optional<T> peek() const noexcept {
        if (fStart == fEnd) return std::nullopt;
        return fRawPtr[fStart];
    }
};