#include "../include/lab5.hpp"
#include <iostream>
#include <cassert>

FixedBlockMemoryResource::FixedBlockMemoryResource(size_t capacityBytes) : capacity(capacityBytes) {
    buffer = ::operator new(capacity);
    freeBlocks[buffer] = capacity;

    std::cout << "Выделено " << capacity << " байтов.\n";
}

FixedBlockMemoryResource::~FixedBlockMemoryResource() {
    if (!usedBlocks.empty()) {
        std::cerr << "Утечка памяти.";
    }
    ::operator delete(buffer);
}

void* FixedBlockMemoryResource::do_allocate(size_t bytes, size_t alignment) {

    for (auto iter = freeBlocks.begin(); iter != freeBlocks.end(); ++iter) {
        void* ptr = iter->first;
        size_t size = iter->second;

        void* aligned_ptr = ptr;
        size_t space = size;

        if (std::align(alignment, bytes, aligned_ptr, space)) {
            freeBlocks.erase(iter);
            size_t used = static_cast<char*>(aligned_ptr) - static_cast<char*>(ptr);
            size_t remainingSize = size - used - bytes;
            if (used > 0) {
                freeBlocks[ptr] = used;
            }
            if (remainingSize > 0) {
                freeBlocks[static_cast<char*>(aligned_ptr) + bytes] = remainingSize;
            }
            usedBlocks[aligned_ptr] = bytes;
            return aligned_ptr;
        }
    }
    throw std::bad_alloc();
}

void FixedBlockMemoryResource::do_deallocate(void* p, size_t, size_t) {
    auto iter = usedBlocks.find(p);
    if (iter != usedBlocks.end()) {
        size_t size = iter->second;
        usedBlocks.erase(iter);
        freeBlocks[p] = size;
    }
}

bool FixedBlockMemoryResource::do_is_equal(
    const std::pmr::memory_resource& other
) const noexcept {
    return this == &other;
}


template <class T, class Alloc>
PmrQueue<T, Alloc>::PmrQueue(const Alloc& alloc) : allocator(alloc) {}

template <class T, class Alloc>
PmrQueue<T, Alloc>::~PmrQueue() {
    while (!empty()) {
        pop();
    }
}

template <class T, class Alloc>
bool PmrQueue<T, Alloc>::empty() const { 
    return count == 0; 
}

template <class T, class Alloc>
size_t PmrQueue<T, Alloc>::size() const { 
    return count; 
}

template <class T, class Alloc>
void PmrQueue<T, Alloc>::push(const T& value) {
    Node* n = allocator.allocate(1);
    std::allocator_traits<NodeAlloc>::construct(allocator, n, value, nullptr);

    if (tail) {
        tail->next = n;
    } else {
        head = n;
    }
    tail = n;

    ++count;
}

template <class T, class Alloc>
void PmrQueue<T, Alloc>::pop() {
    assert(head != nullptr);

    Node* old = head;
    head = head->next;
    if (!head) {
        tail = nullptr;
    }
    std::allocator_traits<NodeAlloc>::destroy(allocator, old);
    allocator.deallocate(old, 1);
    --count;
}

template <class T, class Alloc>
T& PmrQueue<T, Alloc>::front() { 
    return head->value; 
}

template <class T, class Alloc>
T& PmrQueue<T, Alloc>::back() { 
    return tail->value;
}

template <class T, class Alloc>
typename PmrQueue<T, Alloc>::iterator PmrQueue<T, Alloc>::begin() {
    return iterator(head);
}

template <class T, class Alloc>
typename PmrQueue<T, Alloc>::iterator PmrQueue<T, Alloc>::end() {
    return iterator(nullptr);
}

template class PmrQueue<int>;
template class PmrQueue<Example>;