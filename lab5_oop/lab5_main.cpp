#include "./include/lab5.hpp"
#include <iostream>

int main() {

    FixedBlockMemoryResource memory(4096);
    std::pmr::polymorphic_allocator<int> intAlloc(&memory);
    std::pmr::polymorphic_allocator<Example> complexAlloc(&memory);

    std::cout << "Очередь с простыми типами (int):\n";
    PmrQueue<int> queue_int(intAlloc);

    queue_int.push(1);
    queue_int.push(2);
    queue_int.push(3);
    queue_int.push(4);
    queue_int.push(5);
    queue_int.push(6);

    for (int z : queue_int) 
        std::cout << z << " ";
    std::cout << "\n";

    queue_int.pop();

    for (int z : queue_int) 
        std::cout << z << " ";
    std::cout << "\n";

    std::cout << "Очередь со сложными типами (struct с несколькими полями):\n";
    PmrQueue<Example> queue_struct(complexAlloc);

    queue_struct.push(Example(1, 2));
    queue_struct.push(Example(3, 4));
    queue_struct.push(Example(5, 6));

    for (const auto& w : queue_struct)
        std::cout << "(" << w.x << ", " << w.y << ")";
    std::cout << "\n";

    queue_struct.pop();

    for (const auto& w : queue_struct)
        std::cout << "(" << w.x << ", " << w.y << ")";
    std::cout << "\n";

    return 0;
}