#pragma once
#include <iostream>
#include <stdexcept>
#include <algorithm>

template<typename T>
class TernaryTree
{
public:
    using TTree = TernaryTree<T>;
    using TSubTree = TTree*;

private:
    T fKey;                // The data
    TSubTree fSubTrees[3]; // The three "slots" for children

    // This is the "Sentinel" constructor. 
    // It's already done because it's a special system-created node.
    TernaryTree() : fKey(T()) {
        for (size_t i = 0; i < 3; i++) fSubTrees[i] = this;
    }

public:
    static TTree NIL; // The "Empty Tree" symbol

    // --- PROBLEM 1: YOUR PRACTICE STARTS HERE ---
    TernaryTree(const T& aKey);
    ~TernaryTree();

    const T& operator*() const;
    bool empty() const;
    bool leaf() const;
    size_t height() const;

    void addSubTree(size_t aSubtreeIndex, const TTree& aTTree);
    const TTree& removeSubTree(size_t aSubtreeIndex);
    
    // Getters for testing
    const TTree& getLeft() const { return *fSubTrees[0]; }
    const TTree& getMiddle() const { return *fSubTrees[1]; }
    const TTree& getRight() const { return *fSubTrees[2]; }
};

template<typename T>
TernaryTree<T> TernaryTree<T>::NIL;