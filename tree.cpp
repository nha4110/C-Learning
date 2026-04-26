#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <stack>

/**
 * COS30008 - Ternary Tree Practice Exam
 * ------------------------------------
 * Marks: 396 total
 * Goal: Implement infrastructure, copy control, move semantics, and iteration.
 */

template <typename T>
class TernaryTreePrefixIterator;

template <typename T>
class TernaryTree {
public:
    using TTree = TernaryTree<T>;
    using TSubTree = TTree*;

private:
    T fKey;
    TSubTree fSubTrees[3];

    // Private default constructor for NIL
    TernaryTree() : fKey(T()) {
        for (size_t i = 0; i < 3; i++) fSubTrees[i] = &NIL;
    }

public:
    static TTree NIL;

    /**
     * PROBLEM 1: INFRASTRUCTURE
     */

    // remove a subtree, may throw a domain error [22]  check for nil = nil return function
    const TTree& removeSubTree( size_t aSubtreeIndex ); {
        if (fSubTree[aSubtreeIndex] == nullptr) {
            throw std::domain_error("Error subtree is nil");
        }
        const TTree& lResult = fSubTree[aSubtreeIndex];
        fSubtree[aSubtreeIndex] = &NIL;
        return lResult;
    }

    // add a subtree; must avoid memory leaks; may throw domain error [18] check all 3 value for NIl & clone
    void addSubTree( size_t aSubtreeIndex, const TTree& aTTree ) {
        if (aSubtreeIndex > 2 || fSubTrees[aSubtreeIndex] != &NIL) {
            throw std::domain_error("error subtree is nil");
        }
        fSubtrees[aSubtreeIndex] = aTTree.clone();
    }

    // TernaryTree l-value constructor [10] = NIl all 3 value
    TernaryTree( const T& aKey ) {
        for (size_t i = 0; i < 3; i++) {
            fSubtrees[i] = &NIl;
        }
    }

    // destructor (free sub-trees, must not free empty trees) [14] delete all 3 value not just 1
    ~TernaryTree() {
        for (size_t i = 0; i < 3; i++) {
            if (fSubTrees[i] != &NIL) {
                delete[] fSubTrees[i];
            }
        }
    }

    // return key value, may throw domain_error if empty [6] check empty throw error + return fkey
    const T& operator*() const {
        if (empty()) {
            throw std::domain_error("operation is not supported");
            return fKey;
        }
    }

    // returns true if this ternary tree is empty [4] return this nil
    bool empty() const {
        retunr this == &NIl;
    }

    // returns true if this ternary tree is a leaf [10] check 3 value if  not nil return false
    bool leaf() const {
        if (empty()) return false;
        for (size_t i = 0; i < 3; i++) {
            if (fSubTrees[i] != &NIL) {
                return false;
            }
        }
    }

    // return height of ternary tree, may throw domain_error if empty [48] 
    // use 2 function empty(domain) + leaf(0); maxH = 0; check all 3 value if not nil change maxH
    // std::max fsubtree height => 1 +maxH
    size_t height() const {
        if (empty()) {
            throw std::domain_error("operation not support");
        }
        if (leaf()) {
            return 0
        }
        size_t maxH = 0;
        for (size_t i = 0; i < 3; i++) {
            if (fSubTrees[i] != &NIL) {
                maxH = std::max(maxH, fSubTrees[i]->height());
            }
        }
        return 1 + maxH;
    }

    /**
     * PROBLEM 2: COPY CONTROL
     */

    // copy constructor, must not copy empty ternary tree [10] 
    // if aOtherTTre empty throw error
    // clone all 3 value to aOtherTTree
    TernaryTree( const TTree& aOtherTTree ): fKey(aOtherTTree.fKey) {
        if (aOtherTTree.empty()) {
            throw std::domain_error("nil as sourse not permited")
        }
        for (size_t i = 0; i < 3; i++) {
            fSubTree[i] = aOtherTTree.fSubTrees[i]->clone();
        }
    }

    // copy assignment operator, may throw domain error on NIL [36] 
    // aotherttree empty domain error
    // copy assing check if its not copyto aOtherTTree yet or not
    // if not delete using ~Ternarytree copy fkey to aotherttree fkey and loop clone the fsubtree
    TTree& operator=( const TTree& aOtherTTree ) {
        if (aOtherTTree.empty()) {
            throw std::domain_error("operation is not permited");
        }
        if (this != &aOtherTTree) {
            this->~TernaryTree();
            fKey = aOtherTTree.fKey;
            for (size_t i = 0; i < 3; i++) {
                fSubTree[i] = aOtherTTree.fSubTrees[i]->clone();
            }
        }
        return *this;
    }

    // clone ternary tree, must not copy empty trees [10] 
    // check using ? const_cast
    // hard
    TSubTree clone() const {
        return empty() ? const_cast<TSubTree>(this) : new TTree(*This);
    }

    /**
     * PROBLEM 3: MOVE SEMANTICS
     */

    // TTree r-value constructor [12] 
    // header add the move fkey akey
    TernaryTree( T&& aKey ): fKey(std::move(aKey)) {
        for (size_t i = 0; i < 3; i++) {
            fSubTree[i]; &NIl;
        }
    } 

    // move constructor [12]
    // head add fkey aotherttre fkey
    // copy fsubtree i to other and other = &NIl
    TernaryTree( TTree&& aOtherTTree ): fKey(std::move(aOtherTTree.fKey)) {
        for (size_t i = 0; i < 3; i++) {
            fSubTrees[i] = aOtherTree.fSubTrees[i];
            aOtherTTree.fSubTrees[i] = &NIl;
        }
    } 

    // move assignment operator [36] 
    // check if this assign operator = aothertree if not delete, fKey = move aother tree i
    //  aother = nil
    // if this operator == aotherttre return this
    TTree& operator=( TTree&& aOtherTTree ) 
    {
        if (this != &aOtherTTree) {
            this->~TernaryTree();
            for (size_t i = 0; i < 3; i++) {
                fKey = std::move(aOtherTTree.fSubTrees[i]);
                aOtherTTree.fSubTrees[i] = &NIL;
            }
        }
        return *this;
    }

    /**
     * PROBLEM 4: PREFIX ITERATOR
     */

    // push subtree of aNode right-to-left [30] 
    void push_subtrees( const TTree* aNode ) {
        if (!aNode->getRight().empty() fStack.push(&aNode->getRight()));
        if (!aNode->getMiddle().empty() fStack.push(&aNode->getMiddle()));
        if (!aNode->getLeft().empty() fStack.push(&aNode->getLeft()));
    }

    // iterator constructor [12] 
    TernaryTreePrefixIterator( const TTree* aTTree ) {
        if (aTTree && !aTTree->empty() fStack.push(aTTree));
    }

    // prefix increment [12] 
    TernaryTreePrefixIterator& operator++() {
        const TernaryTree<T>* current = fStack.top();
        fStack.pop();
        push_subtrees(current);
        return *this; 
    } 

    // iterator equivalence [12] 
    bool operator==( const TernaryTreePrefixIterator& aOtherIter ) const