#pragma once

#include <stdexcept>
#include <algorithm>

// Forward declaration of the iterator (used in Problem 4)
template<typename T>
class TernaryTreePrefixIterator;

template<typename T>
class TernaryTree {
public:
    using TTree = TernaryTree<T>;
    using TSubTree = TTree*;

private:
    T fKey;
    TSubTree fSubTrees[3]; // 0: Left, 1: Middle, 2: Right

    // 1a. Private constructor for NIL (The Sentinel)
    // Used only to create the unique "Empty Tree" object
    TernaryTree() : fKey(T()) {
        for (size_t i = 0; i < 3; i++) {
            fSubTrees[i] = this; 
        }
    }

public:
    using Iterator = TernaryTreePrefixIterator<T>;
    
    // The static sentinel representing an empty tree
    static TTree NIL;

    // --- Infrastructure Methods (Problem 1) ---
    TernaryTree(const T& aKey);
    ~TernaryTree();
    
    const TTree& removeSubTree(size_t aSubtreeIndex);
    void addSubTree(size_t aSubtreeIndex, const TTree& aTTree);
    
    const T& operator*() const;
    bool empty() const;
    bool leaf() const;
    size_t height() const;

    // --- Copy/Move Semantics (Problem 2 & 3) ---
    // (Note: To keep this focused on Problem 1, I've left these for later)
    TSubTree clone() const; 

    // Getters provided by the exam paper
    const TTree& getLeft() const { return *fSubTrees[0]; }
    const TTree& getMiddle() const { return *fSubTrees[1]; }
    const TTree& getRight() const { return *fSubTrees[2]; }
};

// Initialize the static NIL sentinel
template<typename T>
TernaryTree<T> TernaryTree<T>::NIL;

// Inclusion of the implementation file
#include "TernaryTree.hpp"