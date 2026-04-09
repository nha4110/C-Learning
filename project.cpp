#include "TernaryTree.h"

// 1b. Constructor
template<typename T>
TernaryTree<T>::TernaryTree(const T& aKey) : fKey(aKey) {
    // [HINT]: Every new node starts with 3 empty children.
    // Set each element in fSubTrees to point to the address of NIL.
    for (size_t i = 0; i < 3; i++) {
        fSubTrees[i] = &NIL;
    }
}

// 1c. Destructor
template<typename T>
TernaryTree<T>::~TernaryTree() {
    // [HINT]: Recurse through children. If a child is NOT NIL, delete it.
    // [CRITICAL]: Deleting &NIL will crash the program.
    for (size_t i = 0; i < 3; i++) {
        if (!fSubTrees[i]->empty()) {
            delete fSubTrees[i];
        }
    }
}

// 1d. Basic Queries
template<typename T>
bool TernaryTree<T>::empty() const {
    // [HINT]: Compare 'this' pointer to '&NIL'.
    return this == &NIL;
}

template<typename T>
bool TernaryTree<T>::leaf() const {
    // [HINT]: A leaf is a real node (not NIL) where all 3 children are NIL.
    return !empty() && fSubTrees[0]->empty() && fSubTrees[1]->empty() && fSubTrees[2]->empty();
}

template<typename T>
const T& TernaryTree<T>::operator*() const {
    // [HINT]: Throw std::domain_error if empty.
    if (empty()) throw std::domain_error("NIL has no value.");
    return fKey;
}

// 1e. Subtree Management
template<typename T>
void TernaryTree<T>::addSubTree(size_t aSubtreeIndex, const TTree& aTTree) {
    if (aSubtreeIndex >= 3) throw std::out_of_range("Illegal index");
    
    // [HINT]: Check if the slot is currently NIL. 
    // If not, it means there is already a tree there (avoid memory leak).
    if (!fSubTrees[aSubtreeIndex]->empty()) {
        throw std::domain_error("Subtree is not NIL");
    }

    // In a real exam, you'd use aTTree.clone().
    // For now, let's assume clone() is implemented.
    fSubTrees[aSubtreeIndex] = const_cast<TTree&>(aTTree).clone();
}

template<typename T>
const TernaryTree<T>& TernaryTree<T>::removeSubTree(size_t aSubtreeIndex) {
    if (aSubtreeIndex >= 3) throw std::out_of_range("Illegal index");

    // [HINT]: If the slot is NIL, there's nothing to remove.
    if (fSubTrees[aSubtreeIndex]->empty()) {
        throw std::domain_error("Subtree is NIL");
    }

    const TTree& result = *fSubTrees[aSubtreeIndex];
    fSubTrees[aSubtreeIndex] = &NIL; // Reset the slot to empty
    return result;
}

// 1f. Recursive Height
template<typename T>
size_t TernaryTree<T>::height() const {
    if (empty()) throw std::domain_error("Operation not supported");
    if (leaf()) return 0;

    // [HINT]: Find the maximum height among the 3 subtrees.
    // [CRITICAL]: Only call .height() if a child is not empty!
    size_t maxH = 0;
    for (size_t i = 0; i < 3; i++) {
        if (!fSubTrees[i]->empty()) {
            size_t currentH = fSubTrees[i]->height();
            if (currentH > maxH) maxH = currentH;
        }
    }
    return 1 + maxH;
}

// Temporary Clone Implementation for Problem 1 to work
template<typename T>
TernaryTree<T>* TernaryTree<T>::clone() const {
    if (empty()) return const_cast<TTree*>(this);
    TTree* result = new TTree(fKey);
    for (size_t i = 0; i < 3; i++) {
        result->fSubTrees[i] = fSubTrees[i]->clone();
    }
    return result;
}