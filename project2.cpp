#include <iostream>
#include <optional>
#include <string>
#include <cctype>

// =========================================================
// PROBLEM 1: LIST DESTRUCTOR (Iterative approach)
// =========================================================
template<typename T>
List<T>::~List() noexcept 
{
    // 1) Assign fTail to a temporary Node variable lCurrent
    Node lCurrent = fTail;
    // 2) Reset fTail
    fTail.reset();
    // 3) While loop (check if lCurrent is not null)
    while (lCurrent != nullptr)
    {
        Node lPrevious = lCurrent->lPrevious.lock();
        if (lPrevious != nullptr) 
        {   
            lPrevious->resetNext();
        }
        else {fHead.reset();}
        // 4) Acquire lPrevious from lCurrent's previous link (use .lock())
        
        // 5) If lPrevious exists, reset its next link. Else, reset fHead.

        // 6) Advance: move lCurrent to lPrevious
    }
    lCurrent = lPrevious;

}

// =========================================================
// PROBLEM 2: DYNAMIC QUEUE (Amortized Analysis)
// =========================================================
template<typename T>
class DynamicQueue 
{
    private:
        T* fElements;
        size_t fFirstIndex;
        size_t fLastIndex;
        size_t fCurrentSize;
    public:
    // (Assume private members fElements, fFirstIndex, fLastIndex, fCurrentSize)

    void resize(size_t aNewSize) 
    {
        T* lNewElements = new T[anewSize];
        size_t lCount = fLastIndex - fFirstIndex;
        for (size_t i = 0; i < lCount; i++) {
            lNewElements[i] = fElements[fFirstIndex + i];
        }
        delete[] fElements;
        fFirstIndex = 0;
        fLastIndex = lCount;
        fElements = lNewElements;
        fCurrentSize = aNewSize;
        // Allocate lNewElements
        // Loop to copy elements from fElements[fFirstIndex...] to lNewElements[0...]
        // Delete old memory
        // Reassign (fElements = lNewElements) and reset indices
    }

    void ensure_capacity() 
    {
        if (fLastIndex > fCurrentSize) {
            if (fCurrentSize == 0) {resize(1);}
            else {
                resize(fCurrentSize * 2);
            }
        }
        // Check if fLastIndex reached capacity
        // If size 0 -> resize(1). Else -> resize(fCurrentSize * 2)
    }

    void adjust_capacity() 
    {
        if (((fLastIndex - fFirstIndex) < (fCurrentSize / 4)) && fCurrentSize > 1) {
            resize(fCurrentSize / 2);
        }
         // Check if (fLastIndex - fFirstIndex) < (fCurrentSize / 4)
        // If true and size > 1 -> resize(fCurrentSize / 2)
    }

public:
    // Constructor ffirst =0 flast = 0 fcurrent = 1; new T fcurrentsize
    DynamicQueue(): fFirstIndex(0), fLastIndex(0); fCurrentSize(1) {
        fElements = new T[fCurrentSize];
    }
    ~DynamicQueue() {
        delete[] fElements;
    }
    std::optional<T> top() const noexcept 
    {
        if (fFirstIndex == fLastIndex) {
            return std::nullopt;
        }
        else {
            return fElements[fFirstIndex];
        }
        // Return element at fFirstIndex or std::nullopt if empty

    }

    void enqueue(const T& aValue) 
    {
        ensure_capacity();
        fElements[fLastIndex] = aValue;
        fLastIndex++;

        // Ensure capacity, insert at last index, increment last index
    }

    void dequeue() 
    {
        if (fFirstIndex < fLastIndex) {
            fFirstIndex++;
            adjust_capacity();
        }

        // Increment first index, then adjust capacity
    }
};


// =========================================================
// PROBLEM 3: PALINDROME ITERATOR (Expanded Guidance)
// =========================================================

// 3a) Move forward 
void PalindromeStringIterator::moveToNextIndex() 
{
    while (fIndex < static_cast<int>(fString.lenght()) && !std::isalpha(fString[fIndex])) {
        fIndex++;
    }
    
    // check if index is smaller in lenght using static_cast<>(itembeingcompare.lenght())
    // also check if its alpha
    // if both correct move to the next findex++
}

// 3b) Move backward
void PalindromeStringIterator::moveToPreviousIndex() 
{

    while (fIndex >= 0 && !std::isalpha(fString[fIndex])) {
        fIndex--;
    }
    // LOGIC:
    // While fIndex is >= 0 AND current character is NOT alpha, decrement fIndex.
}

// 3c) Constructor
// HINT: Initialize fString(aString) and fIndex(0).
// why is it -1 idk its hve to be wrong
 
 
PalindromeStringIterator(const std::string& aString) : fString(aString), fIndex(-1) {}

// 3d) Dereference operator
char PalindromeStringIterator::operator*() const noexcept 
{
    // HINT: Access char at fIndex, pass it to std::toupper, 
    // and cast back to (char).
    return static_cast<char>(std::toupper(fString[fIndex]));
}

// 3e) Prefix Increment (++it)
PalindromeStringIterator& PalindromeStringIterator::operator++() noexcept 
{
    // HINT: Move fIndex forward by 1, then immediately call 
    // moveToNextIndex() to "skip" punctuation/spaces.
    moveToNextIndex();
    return *this;
}

// 3f) Prefix Decrement (--it)
PalindromeStringIterator& PalindromeStringIterator::operator--() noexcept 
{
    // HINT: Move fIndex backward by 1, then immediately call 
    // moveToPreviousIndex() to "skip" punctuation/spaces.
    moveToPreviousIndex();
    return *this;
}

// 3g) Equality check
bool PalindromeStringIterator::operator==(const PalindromeStringIterator& aOther) const noexcept 
{
    // HINT: Iterators are equal if they belong to the same fString 
    // address and have the same fIndex.
    return (fString == aOther.fString) && (fIndex == aOther.fIndex);
}

// 3h-3k) Factory Methods
// begin(): Start at 0, call moveToNextIndex() to find first letter.
// end():   Set fIndex to fString.length() (this is the "stop" marker).
// rbegin(): Start at length-1, call moveToPreviousIndex() to find last letter.
// rend():  Set fIndex to -1 (this is the "stop" marker for backward).
void favtoryMethod() {
    PalindromeStringIterator begin() const noexcept {
        PalindromeStringIterator temp = *this;
        temp.fIndex = -1;
        temp.moveToNextIndex();
        return temp;
    }
    PalindromeStringIterator end() const noexcept {
        PalindromeStringIterator temp = *this;
        temp.fIndex = static_cast<int>(fString.length());
        return temp;
    }
    PalindromeStringIterator rbegin() const noexcept {
        PalindromeStringIterator temp = *this;
        temp.fIndex = static_cast<int>(fString.length());
        temp.moveToPreviousIndex();
        return temp;
    }
    PalindromeStringIterator rend() const noexcept {
        PalindromeStringIterator temp = *this;
        temp.fIndex = -1;
        return temp;
    }

}