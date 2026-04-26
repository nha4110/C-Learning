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
        if (fSubTrees[aSubtreeIndex]->empty()) {
            throw std:domain_error("is Nil");
        }
        const TTree& result = fSubTrees[aSubtreeIndex];
        fSubTrees[aSubtreeIndex] = &NIL;
        return result;
    }

    // add a subtree; must avoid memory leaks; 
    // may throw domain error [18] check all 3 value for NIl & clone
    void addSubTree( size_t aSubtreeIndex, const TTree& aTTree ) {
        if (fSubTrees[aSubtreeIndex] != &NIl || aSubtreeIndex > 2) {
            throw std::domain_error("is not nil");
        }
        fSubTrees[aSubtreeIndex] = aTTree.clone();
    }

    // TernaryTree l-value constructor [10] = NIl all 3 value
    TernaryTree( const T& aKey ): fKey(aKey) {
        for (size_t i = 0; i < 3; i++) {
            fSubTrees[i] = &NIl;
        }
    }

    // destructor (free sub-trees, must not free empty trees) [14] delete all 3 value not just 1
    ~TernaryTree() {
        for (size_t i = 0; i < 3; i++) {
            if (fSubTrees[i] != &NIL) {
                delete fSubTrees[i];
            }
        }
    }

    // return key value, may throw domain_error if empty [6] check empty throw error + return fkey
    const T& operator*() const {
        if (empty()) {
            throw std::domain_error("invalid");
            return fKey;
        }
    }

    // returns true if this ternary tree is empty [4] return this nil
    bool empty() const {
        return this == &NIL;
    }

    // returns true if this ternary tree is a leaf [10] check 3 value if  not nil return false
    bool leaf() const {
        if (empty()) {return false}
        for (size_t i = 0; i < 3; i++) {
            if (fSubTrees[i] != &NIl) {
                return false;
            }
        }
        return true;
    }

    // return height of ternary tree, may throw domain_error if empty [48] 
    // use 2 function empty(domain) + leaf(0); maxH = 0; check all 3 value if not nil change maxH
    // std::max fsubtree height => 1 +maxH
    size_t height() const {
        if (empty()) {throw std::domain_error("invalid ");}
        if (leaf()) {return 0;}
        size_t maxH = 0;
        for (size_t i = 0; i < 3; i++) {
            if (fSubTrees[i] != &NIl) {
                maxH = std::max(maxH, fSubTrees[i]->height());
            }
        }
        return 1 + maxH;
    }

    /**
     * PROBLEM 2: COPY CONTROL
     */

    // copy constructor, must not copy empty ternary tree [10] 
    // header add fkey
    // if aOtherTTre empty throw error
    // clone all 3 value to aOtherTTree
    TernaryTree( const TTree& aOtherTTree ): fkey(aOtherTTree.fkey){
        if (aOtherTTre.empty()) {
            throw std::domain_error("invalid index");
        }
        for (size_t i = 0; i < 3; i++) {
            fSubTrees[i] = aOtherTree.fSubTrees.clone();
        }
    }

    // copy assignment operator, may throw domain error on NIL [36] 
    // aotherttree empty domain error
    // copy assing check if its not copyto aOtherTTree yet or not
    // if not delete using ~Ternarytree copy fkey to aotherttree fkey and loop clone the fsubtree
    TTree& operator=( const TTree& aOtherTTree ) {
        if (aOtherTree.empty()) {
            if (this != aOtherTree) {
                this->~TernaryTree();
                fKey = aOtherTree.fkey;
                for (size_t i = 0; i < 3; i++) {
                    fSubTrees[i] = aOtherTree.fSubTrees[i]->clone();
                }
            }
        }
        retun *this;
    }

    // clone ternary tree, must not copy empty trees [10] 
    // check using ? const_cast
    // hard
    TSubTree clone() const {
        return empty() ? const_cast<fSubTree>(this) : new TTree(*this);
    }


    /**
     * PROBLEM 3: MOVE SEMANTICS
     */

    // TTree r-value constructor [12] 
    // header add the move fkey akey
    // 3 value = nil
    TernaryTree( T&& aKey ): fkey(std::move(akey)) {
        for (size_t i = 0; i < 3; i++) {
            fSubTrees[i] = &NIl;
        }
    } 

    // move constructor [12]
    // head add fkey aotherttre fkey
    // copy fsubtree i to other and other = &NIl
    TernaryTree( TTree&& aOtherTTree ): fkey(std::move(aOtherTree.fKey)) {
        for (size_t i = 0; i < 3; i++) {
            fSubTrees[i] = aOtherTree.fSubTree[i];
            aOtherTree.fSubTrees[i] = &NIL;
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
            fKey = std::move(aOtherTree.fkey);
            for (size_t i = 0; i < 3; i++) {
                fSubTrees[i] = aOtherTree.fSubTree[i];
                aOtherTree.fSubTrees[i] = &NIL;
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