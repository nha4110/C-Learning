#include <iostream>
#include <optional>
#include <cassert>

template <typename T>
class DynamicQueue {
private:
    T* fElements;
    size_t fFirstIndex;
    size_t fLastIndex;
    size_t fCurrentSize;

    // --- 2a: RESIZE LOGIC ---
    void resize(size_t aNewSize) {
        // 1. Create a brand new "Warehouse" (Heap array)
        T* lNewWarehouse = new T[aNewSize];

        // 2. Move items from the old warehouse to the NEW one
        // We start placing items at index 0 in the new warehouse
        size_t lOldCount = fLastIndex - fFirstIndex;
        for (size_t i = 0; i < lOldCount; i++) {
            lNewWarehouse[i] = fElements[fFirstIndex + i];
        }

        // 3. Burn down the old warehouse (Free memory)
        delete[] fElements;

        // 4. Update the records
        fElements = lNewWarehouse;
        fCurrentSize = aNewSize;
        fFirstIndex = 0;        // Reset to start
        fLastIndex = lOldCount; // Next free slot is right after the data
    }

    // --- 2b: ENSURE CAPACITY ---
    void ensure_capacity() {
        // If the next free slot (LastIndex) is outside our warehouse...
        if (fLastIndex >= fCurrentSize) {
            // Double the size (Dr. Lumpe's O(1) trick!)
            resize(fCurrentSize * 2);
        }
    }

    // --- 2c: ADJUST CAPACITY ---
    void adjust_capacity() {
        size_t lActiveElements = fLastIndex - fFirstIndex;
        // If we are using less than 1/4 of the warehouse, shrink it!
        if (lActiveElements <= fCurrentSize / 4 && fCurrentSize > 1) {
            resize(fCurrentSize / 2);
        }
    }

public:
    // --- 2d: CONSTRUCTOR ---
    DynamicQueue() : 
        fElements(new T[1]), // Start with a small room for 1 item
        fFirstIndex(0), 
        fLastIndex(0), 
        fCurrentSize(1) 
    {}

    ~DynamicQueue() noexcept {
        delete[] fElements;
    }

    // --- 2g: ENQUEUE ---
    void enqueue(const T& aValue) {
        ensure_capacity();           // Make sure there is room
        fElements[fLastIndex] = aValue; // Put item in the "Next Free Slot"
        fLastIndex++;                // Move the marker forward
    }

    // --- 2h: DEQUEUE ---
    void dequeue() {
        if (fFirstIndex < fLastIndex) {
            fFirstIndex++;           // Just move the front marker forward
            adjust_capacity();       // See if the warehouse is now too big
        }
    }

    // --- 2f: TOP ---
    std::optional<T> top() const noexcept {
        if (fFirstIndex == fLastIndex) {
            return std::nullopt;     // Empty!
        }
        return fElements[fFirstIndex]; // Look at the front
    }
};