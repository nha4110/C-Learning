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
        // 4) Acquire lPrevious from lCurrent's previous link (use .lock())
        
        // 5) If lPrevious exists, reset its next link. Else, reset fHead.
        if (lPrevious != nullptr) {
            lPrevious->lNext.reset();
        }
        else {
            fHead.reset();
        }
        // 6) Advance: move lCurrent to lPrevious
        lCurrent = lPrevious
    }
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
        T* lNewElements = new T[aNewSize];
        lCount = fLastIndex - fFirstIndex;
        for (size_t i = 0; i < lCount) {
            lNewElements = fElements[fFirstIndex + i];
        }
        delete[] fElements;
        fElements = lNewElements;
        fFirstIndex = 0;
        fLastIndex = lCount;
        fCurrentSize = aNewSize;

        // Allocate lNewElements
        // Loop to copy elements from fElements[fFirstIndex...] to lNewElements[0...]
        // Delete old memory
        // Reassign (fElements = lNewElements) and reset indices
    }

    void ensure_capacity() 
    {
        if (fLastIndex == fCurrentSize) {
            if (fCurrentSize == 0) {resize(1)}
            else {resize(fCurrentSize * 2)}
        }
        // Check if fLastIndex reached capacity
        // If size 0 -> resize(1). Else -> resize(fCurrentSize * 2)
    }

    void adjust_capacity() 
    {
        if ((fLastIndex - fFirstIndex) < (fCurrentSize / 4) && fCurrentSize > 1) {
            resize(fCurrentSize / 2);
        }
        // Check if (fLastIndex - fFirstIndex) < (fCurrentSize / 4)
        // If true and size > 1 -> resize(fCurrentSize / 2)
    }

public:
    std::optional<T> top() const noexcept 
    {
        // Return element at fFirstIndex or std::nullopt if empty
        if (fFirstIndex != fLastIndex) {
            return fElements[fFirstIndex];
        }
        else {
            return std::nullopt;
        }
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
        fFirstIndex++;
        adjust_capacity();
        // Increment first index, then adjust capacity
    }
};


// =========================================================
// PROBLEM 3: PALINDROME ITERATOR (Expanded Guidance)
// =========================================================

// 3a) Move forward 
void PalindromeStringIterator::moveToNextIndex() 
{
    while (!(fIndex < static_cast<int>(fString.lenght())) && !std::isalpha(fIndex))
    {
        /* code */
        fIndex++;
    }
    
    // HINT: Use static_cast<int>(fString.length()) to compare with fIndex safely.
    // LOGIC: 
    // While fIndex is less than length AND the character at fString[fIndex] 
    // is NOT an alphabet letter ( !std::isalpha(...) ), increment fIndex.
}

// 3b) Move backward
void PalindromeStringIterator::moveToPreviousIndex() 
{
    while (fIndex >= 0 && !std::isalpha(fIndex))
    {
        /* code */
        fIndex--;
    }
    
    // LOGIC:
    // While fIndex is >= 0 AND current character is NOT alpha, decrement fIndex.
}

// 3c) Constructor
// HINT: Initialize fString(aString) and fIndex(0).
 
 
PalindromeStringIterator::PalindromeStringIterator(const std::string& aString): fString(new  string[aString]), fIndex(0) {}

// 3d) Dereference operator
char PalindromeStringIterator::operator*() const noexcept 
{
    // HINT: Access char at fIndex, pass it to std::toupper, 
    // and cast back to (char).
    //idk
}

// 3e) Prefix Increment (++it)
PalindromeStringIterator& PalindromeStringIterator::operator++() noexcept 
{
    // HINT: Move fIndex forward by 1, then immediately call 
    // moveToNextIndex() to "skip" punctuation/spaces.
    fIndex.movetoNextIndex();
    return *this;
}

// 3f) Prefix Decrement (--it)
PalindromeStringIterator& PalindromeStringIterator::operator--() noexcept 
{
    // HINT: Move fIndex backward by 1, then immediately call 
    // moveToPreviousIndex() to "skip" punctuation/spaces.
    fIndex.moveToPreviousIndex();
    return *this;
}

// 3g) Equality check
bool PalindromeStringIterator::operator==(const PalindromeStringIterator& aOther) const noexcept 
{
    // HINT: Iterators are equal if they belong to the same fString 
    // address and have the same fIndex.
    //idk
}

// 3h-3k) Factory Methods
// begin(): Start at 0, call moveToNextIndex() to find first letter.
// end():   Set fIndex to fString.length() (this is the "stop" marker).
// rbegin(): Start at length-1, call moveToPreviousIndex() to find last letter.
// rend():  Set fIndex to -1 (this is the "stop" marker for backward).
void favtoryMethod() {
// what tf start at 0 
    moveToNextIndex();
    fIndex == fString.length();
    moveToPreviousIndex();
    fIndex == -1

}