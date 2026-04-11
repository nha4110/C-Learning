~List() noexcept
{
    // Start at the back of the list
    Node lCurrent = fTail;
    
    // Sever the list's tail pointer so the object itself doesn't hold it
    fTail.reset();

    while (lCurrent)
    {
        // Capture the previous node (requires .lock() because it's a weak_ptr)
        Node lPrevious = lCurrent->fPrevious.lock();

        if (lPrevious)
        {
            // IMPORTANT: Manually break the forward link
            // This prevents the recursive "chain reaction" of deletions
            lPrevious->fNext.reset();
        }
        else
        {
            // If there's no previous, we've reached the start
            fHead.reset();
        }

        // Move backward. When lCurrent is reassigned, the old node is deleted.
        lCurrent = lPrevious;
    }
}