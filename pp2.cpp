#pragma once
#include <iostream>
#include <optional>

template <typename T>
class SecureStorage {
private:
    T* fStore;
    size_t fCount;
    size_t fTotalSpace;

    void adjust_memory(size_t aNewCapacity) {
        T* lTemp = new T[aNewCapacity]; // 1. Must include 'T'
        for (size_t i = 0; i < fCount; i++) {
            lTemp[i] = fStore[i];      // 2. Copying
        }
        delete[] fStore;               // 3. Clear old
        fStore = lTemp;                // 4. Point to new
        fTotalSpace = aNewCapacity;    // 5. Update capacity
    }

    void verify_growth() {
        if (fCount == fTotalSpace) {   // Must use ==
            adjust_memory(fTotalSpace * 2);
        }
    }

    void verify_shrinkage() {
        if (fCount > 0 && fCount <= fTotalSpace / 4) {
            adjust_memory(fTotalSpace / 2);
        }
    }

public:
    SecureStorage() : fStore(new T[1]), fCount(0), fTotalSpace(1) {}

    ~SecureStorage() noexcept {
        delete[] fStore;
    }

    // Disable copying
    SecureStorage(const SecureStorage&) = delete;
    SecureStorage& operator=(const SecureStorage&) = delete;

    void insert(const T& aValue) {
        verify_growth();
        fStore[fCount] = aValue; // Add to index fCount
        fCount++;                // Increment count
    }

    void remove() {
        if (fCount > 0) {
            fCount--;
            verify_shrinkage();
        }
    }

    std::optional<T> retrieve() const noexcept {
        if (fCount == 0) {
            return std::nullopt;
        }
        return fStore[fCount - 1]; // Last item
    }
};