#ifndef LAB5_HPP
#define LAB5_HPP

#include <map>
#include <memory_resource>
#include <iterator>

class FixedBlockMemoryResource : public std::pmr::memory_resource {
    private:
        void* buffer;
        size_t capacity;

        std::map<void*, size_t> freeBlocks;
        std::map<void*, size_t> usedBlocks;

    protected:
        void* do_allocate(size_t bytes, size_t alignment) override;
        void do_deallocate(void* p, size_t bytes, size_t alignment) override;
        bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

    public:
        explicit FixedBlockMemoryResource(size_t capacityBytes);
        ~FixedBlockMemoryResource();
};

template <class T, class Alloc = std::pmr::polymorphic_allocator<T>>
class PmrQueue {
    private: 
        struct Node {
            T value;
            Node* next;

            Node(const T& v, Node* n = nullptr) : value(v), next(n) {}
        };

        using NodeAlloc = typename std::allocator_traits<Alloc>::template rebind_alloc<Node>;
        Node* head = nullptr;
        Node* tail = nullptr;
        size_t count = 0;
        NodeAlloc allocator;

    public:
        explicit PmrQueue(const Alloc& alloc = Alloc());
        ~PmrQueue();

        bool empty() const;
        size_t size() const;

        void push(const T& value);
        void pop();

        T& front();
        T& back();

        class iterator {
            Node* ptr;
        public:
            using iterator_category = std::forward_iterator_tag;
            using value_type = T;
            using reference = T&;
            iterator(Node* p = nullptr) : ptr(p) {}

            reference operator*() const { 
                return ptr->value;
            }
            iterator& operator++() {
                ptr = ptr->next; return *this; 
            }

            bool operator!=(const iterator& other) const { 
                return ptr != other.ptr; 
            }

            bool operator==(const iterator& other) const { 
                return ptr == other.ptr; 
            }
        };

        iterator begin();
        iterator end();
};

struct Example {
    int x, y;
    Example(int x = 0, int y = 0) : x(x), y(y) {}
};

#endif