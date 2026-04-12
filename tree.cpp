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

    // =========================================================
    // PROBLEM 1: BASIC INFRASTRUCTURE [132 Marks]
    // =========================================================

    // 1a) [22 Marks]
    // Task: Remove a subtree and return it.
    // Logic Checklist:
    // [ ] Check if the subtree at aSubtreeIndex is NIL.
    // [ ] If NIL, throw std::domain_error.
    // [ ] Save the subtree address to a temporary variable.
    // [ ] Set the pointer in fSubTrees[aSubtreeIndex] to &NIL.
    // [ ] Return the saved constant reference.
    const TTree& removeSubTree(size_t aSubtreeIndex) {
        
        if (fSubTrees[aSubtreeIndex] == nullptr) {
            throw std::domain_error("subtree is nil");
        }
        const TTree& temp = *fSubTrees[aSubtreeIndex];
        fSubTrees[aSubtreeIndex] = &NIL;
        return temp;
        // what i can understand == nullptr to check if its empty or not to throw domain error
        // if not skip function call temp to call *fSubTree[] where after we can made fsubtree = &NIL and return the function 
        // because temp = fsubtree[] and fsubtree[] = nil
    }

    // 1b) [18 Marks]
    // Task: Add a subtree at the given index.
    // Logic Checklist:
    // [ ] Check if aSubtreeIndex is valid (0, 1, or 2).
    // [ ] Check if the slot fSubTrees[aSubtreeIndex] is currently &NIL.
    // [ ] If invalid or occupied, throw std::domain_error.
    // [ ] Use .clone() on aTTree to create a deep copy and avoid memory leaks.
    // [ ] Assign the clone result to the slot.
    void addSubTree(size_t aSubtreeIndex, const TTree& aTTree) {
        
    }

    // 1c) [10 Marks]
    // Task: L-Value Constructor.
    // Logic Checklist:
    // [ ] Initialize fKey with the provided aKey.
    // [ ] Ensure all 3 elements of fSubTrees are initialized to &NIL.
    TernaryTree(const T& aKey) {
        // YOUR CODE HERE
    }

    // 1d) [14 Marks]
    // Task: Destructor.
    // Logic Checklist:
    // [ ] Loop through the subtrees array.
    // [ ] If a subtree is NOT &NIL, delete it.
    // [ ] IMPORTANT: Never delete &NIL itself.
    ~TernaryTree() {
        // YOUR CODE HERE
    }

    // 1e) [6 Marks]
    // Task: Dereference operator.
    // Logic Checklist:
    // [ ] Check if the current tree is empty via &NIL.
    // [ ] If empty, throw std::domain_error.
    // [ ] Return the payload fKey.
    const T& operator*() const {
        // YOUR CODE HERE
    }

    // 1f) [4 Marks]
    // Task: Check if tree is empty.
    // Logic Checklist:
    // [ ] Return true if 'this' pointer matches the address of &NIL.
    bool empty() const {
        // YOUR CODE HERE
    }

    // 1g) [10 Marks]
    // Task: Check if node is a leaf.
    // Logic Checklist:
    // [ ] A node is a leaf if it is NOT empty AND all 3 subtrees are &NIL.
    bool leaf() const {
        // YOUR CODE HERE
    }

    // 1h) [48 Marks]
    // Task: Calculate height.
    // Logic Checklist:
    // [ ] If empty(), throw std::domain_error (height is undefined).
    // [ ] If leaf(), return 0.
    // [ ] Recursively call height() on all 3 subtrees.
    // [ ] Return 1 + the maximum value among the three child heights.
    size_t height() const {
        // YOUR CODE HERE
    }

    // =========================================================
    // PROBLEM 2: COPY CONTROL [56 Marks]
    // =========================================================

    // 2a) [10 Marks]
    // Task: Copy Constructor.
    // Logic Checklist:
    // [ ] Check if aOtherTTree is &NIL; throw domain_error if so.
    // [ ] Copy the key and clone() all non-empty subtrees.
    TernaryTree(const TTree& aOtherTTree) {
        // YOUR CODE HERE
    }

    // 2b) [36 Marks]
    // Task: Copy Assignment Operator.
    // Logic Checklist:
    // [ ] Handle self-assignment check (this != &aOtherTTree).
    // [ ] Throw domain_error if source is &NIL.
    // [ ] Clean up existing memory (delete non-NIL subtrees).
    // [ ] Deep copy fKey and clone() all subtrees from source.
    TTree& operator=(const TTree& aOtherTTree) {
        // YOUR CODE HERE
    }

    // 2c) [10 Marks]
    // Task: Clone method.
    // Logic Checklist:
    // [ ] If empty(), return 'this'.
    // [ ] Else, return a 'new' TernaryTree that is a deep copy of the current node.
    TSubTree clone() const {
        // YOUR CODE HERE
    }

    // =========================================================
    // PROBLEM 3: MOVE SEMANTICS [60 Marks]
    // =========================================================

    // 3a) [12 Marks]
    // Task: R-Value Constructor (Key).
    // Logic Checklist:
    // [ ] Use std::move to take the key. Initialize subtrees to &NIL.
    TernaryTree(T&& aKey) {
        // YOUR CODE HERE
    }

    // 3b) [12 Marks]
    // Task: Move Constructor (Tree).
    // Logic Checklist:
    // [ ] Steal the fKey and subtree pointers from aOtherTTree.
    // [ ] Set source subtrees to &NIL so the source becomes a leaf/empty.
    TernaryTree(TTree&& aOtherTTree) {
        // YOUR CODE HERE
    }

    // 3c) [36 Marks]
    // Task: Move Assignment Operator.
    // Logic Checklist:
    // [ ] Check self-assignment.
    // [ ] Clean up current memory.
    // [ ] Steal data from source and reset source pointers to &NIL.
    TTree& operator=(TTree&& aOtherTTree) {
        // YOUR CODE HERE
    }

    // Getters for Iterator
    const TTree& getLeft() const { return *fSubTrees[0]; }
    const TTree& getMiddle() const { return *fSubTrees[1]; }
    const TTree& getRight() const { return *fSubTrees[2]; }
};

// =========================================================
// PROBLEM 4: PREFIX ITERATOR [98 Marks]
// =========================================================

template <typename T>
class TernaryTreePrefixIterator {
private:
    std::stack<const TernaryTree<T>*> fStack;

    // 4a) [30 Marks]
    // Task: Push non-empty subtrees to stack for pre-order.
    // Logic Checklist:
    // [ ] To achieve L -> M -> R order from a stack, you must push in REVERSE.
    // [ ] Push Right if not NIL, then Middle if not NIL, then Left if not NIL.
    void push_subtrees(const TernaryTree<T>* aNode) {
        // YOUR CODE HERE
    }

public:
    // 4b) [12 Marks]
    // Task: Iterator Constructor.
    // Logic Checklist:
    // [ ] If aTTree is not NIL, push it onto the stack to start.
    TernaryTreePrefixIterator(const TernaryTree<T>* aTTree) {
        // YOUR CODE HERE
    }

    // 4c) [12 Marks]
    // Task: Prefix Increment (++it).
    // Logic Checklist:
    // [ ] Pop the current top node.
    // [ ] Call push_subtrees() on the node you just popped.
    TernaryTreePrefixIterator& operator++() {
        // YOUR CODE HERE
    }

    // 4d) [12 Marks]
    // Task: Equality operator.
    // Logic Checklist:
    // [ ] Compare the stack size and (if not empty) the address of the top element.
    bool operator==(const TernaryTreePrefixIterator& aOtherIter) const {
        // YOUR CODE HERE
    }
};

// Static member initialization
template <typename T>
TernaryTree<T> TernaryTree<T>::NIL;