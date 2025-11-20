#include <gtest/gtest.h>
#include "../include/lab5.hpp"
#include <memory>
#include <vector>

TEST(FixedBlockMemoryResourceTest, BasicAllocation) {
    FixedBlockMemoryResource memory(1024);
    
    void* ptr1 = memory.allocate(64, 8);
    EXPECT_NE(ptr1, nullptr);
    
    void* ptr2 = memory.allocate(128, 16);
    EXPECT_NE(ptr2, nullptr);
    
    memory.deallocate(ptr1, 64, 8);
    memory.deallocate(ptr2, 128, 16);
}

TEST(FixedBlockMemoryResourceTest, ReuseMemory) {
    FixedBlockMemoryResource memory(256);
    
    void* ptr1 = memory.allocate(100, 8);
    EXPECT_NE(ptr1, nullptr);
    
    memory.deallocate(ptr1, 100, 8);
    
    void* ptr2 = memory.allocate(100, 8);
    EXPECT_NE(ptr2, nullptr);
    
    memory.deallocate(ptr2, 100, 8);
}

TEST(PmrQueueTest, EmptyQueue) {
    FixedBlockMemoryResource memory(1024);
    std::pmr::polymorphic_allocator<int> alloc(&memory);
    PmrQueue<int> queue(alloc);
    
    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.size(), 0);
}

TEST(PmrQueueTest, PushPopInt) {
    FixedBlockMemoryResource memory(1024);
    std::pmr::polymorphic_allocator<int> alloc(&memory);
    PmrQueue<int> queue(alloc);
    
    queue.push(1);
    queue.push(2);
    queue.push(3);
    
    EXPECT_FALSE(queue.empty());
    EXPECT_EQ(queue.size(), 3);
    EXPECT_EQ(queue.front(), 1);
    EXPECT_EQ(queue.back(), 3);
    
    queue.pop();
    EXPECT_EQ(queue.size(), 2);
    EXPECT_EQ(queue.front(), 2);
    EXPECT_EQ(queue.back(), 3);
}

TEST(PmrQueueTest, IteratorInt) {
    FixedBlockMemoryResource memory(1024);
    std::pmr::polymorphic_allocator<int> alloc(&memory);
    PmrQueue<int> queue(alloc);
    
    queue.push(1);
    queue.push(2);
    queue.push(3);
    
    std::vector<int> result;
    for (auto it = queue.begin(); it != queue.end(); ++it) {
        result.push_back(*it);
    }
    
    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 3);
}

TEST(PmrQueueTest, ComplexType) {
    FixedBlockMemoryResource memory(2048);
    std::pmr::polymorphic_allocator<Example> alloc(&memory);
    PmrQueue<Example> queue(alloc);
    
    Example e1(1, 2);
    Example e2(3, 4);
    Example e3(5, 6);
    
    queue.push(e1);
    queue.push(e2);
    queue.push(e3);
    
    EXPECT_EQ(queue.size(), 3);
    EXPECT_EQ(queue.front().x, 1);
    EXPECT_EQ(queue.front().y, 2);
    EXPECT_EQ(queue.back().x, 5);
    EXPECT_EQ(queue.back().y, 6);
    
    queue.pop();
    EXPECT_EQ(queue.front().x, 3);
    EXPECT_EQ(queue.front().y, 4);
}

TEST(PmrQueueTest, IteratorComplexType) {
    FixedBlockMemoryResource memory(2048);
    std::pmr::polymorphic_allocator<Example> alloc(&memory);
    PmrQueue<Example> queue(alloc);
    
    queue.push(Example(1, 10));
    queue.push(Example(2, 20));
    queue.push(Example(3, 30));
    
    int count = 0;
    for (const auto& item : queue) {
        EXPECT_EQ(item.x, count + 1);
        EXPECT_EQ(item.y, (count + 1) * 10);
        count++;
    }
    EXPECT_EQ(count, 3);
}

TEST(PmrQueueTest, ClearOnDestruction) {
    FixedBlockMemoryResource memory(1024);
    
    {
        std::pmr::polymorphic_allocator<int> alloc(&memory);
        PmrQueue<int> queue(alloc);
        
        queue.push(1);
        queue.push(2);
        queue.push(3);
    }
    std::pmr::polymorphic_allocator<int> alloc(&memory);
    PmrQueue<int> newQueue(alloc);
    
    for (int i = 0; i < 5; ++i) {
        EXPECT_NO_THROW(newQueue.push(i));
    }
    EXPECT_EQ(newQueue.size(), 5);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}