#include <gtest/gtest.h>
#include "../include/allocator.h"
#include "../include/queue.h"

using namespace std;

TEST(QueueTest, BasicOperations) 
{
    char buffer[2048];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    auto alloc = pmr::polymorphic_allocator<int>(&memory_resource);
    
    CustomQueue<int> queue{alloc};
    
    EXPECT_TRUE(queue.empty());
    
    queue.enqueue(10);
    queue.enqueue(20);
    queue.enqueue(30);
    
    EXPECT_FALSE(queue.empty());
    EXPECT_EQ(queue.size(), 3);
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(queue.back(), 30);
    
    queue.dequeue();
    EXPECT_EQ(queue.front(), 20);
    EXPECT_EQ(queue.size(), 2);
    
    queue.dequeue();
    queue.dequeue();
    EXPECT_TRUE(queue.empty());
}

TEST(QueueTest, Iterator) 
{
    char buffer[2048];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    auto alloc = pmr::polymorphic_allocator<int>(&memory_resource);
    
    CustomQueue<int> queue{alloc};
    
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    
    int sum = 0;
    for (const auto& item : queue) {
        sum += item;
    }
    EXPECT_EQ(sum, 6);
    
    auto it = queue.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    it++;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, queue.end());
}

TEST(QueueTest, ComplexType) 
{
    struct Person {
        string name;
        int age;
        Person(string n, int a) : name(n), age(a) {}
    };
    
    char buffer[4096];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    auto alloc = pmr::polymorphic_allocator<Person>(&memory_resource);
    
    CustomQueue<Person> queue{alloc};
    
    queue.enqueue(Person("Alice", 25));
    queue.enqueue(Person("Bob", 30));
    
    EXPECT_EQ(queue.size(), 2);
    EXPECT_EQ(queue.front().name, "Alice");
    EXPECT_EQ(queue.back().name, "Bob");
    
    queue.dequeue();
    EXPECT_EQ(queue.front().name, "Bob");
    EXPECT_EQ(queue.front().age, 30);
}

TEST(QueueTest, Exceptions) 
{
    char buffer[1024];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    auto alloc = pmr::polymorphic_allocator<int>(&memory_resource);
    
    CustomQueue<int> queue{alloc};
    
    EXPECT_THROW(queue.front(), runtime_error);
    EXPECT_THROW(queue.back(), runtime_error);
    EXPECT_THROW(queue.dequeue(), runtime_error);
    
    queue.enqueue(42);
    EXPECT_EQ(queue.front(), 42);
    queue.dequeue();
    EXPECT_THROW(queue.dequeue(), runtime_error);
}

TEST(MemoryResourceTest, Allocation) 
{
    char buffer[1024];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    
    void* ptr1 = memory_resource.allocate(64, 8);
    EXPECT_NE(ptr1, nullptr);
    
    void* ptr2 = memory_resource.allocate(128, 8);
    EXPECT_NE(ptr2, nullptr);
    
    memory_resource.deallocate(ptr1, 64, 8);
    memory_resource.deallocate(ptr2, 128, 8);
}

TEST(MemoryResourceTest, Reuse) 
{
    char buffer[512];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    
    void* ptr1 = memory_resource.allocate(64, 8);
    memory_resource.deallocate(ptr1, 64, 8);
    
    void* ptr2 = memory_resource.allocate(64, 8);
    EXPECT_EQ(ptr1, ptr2);
    
    memory_resource.deallocate(ptr2, 64, 8);
}

TEST(MemoryResourceTest, OutOfMemory) 
{
    char buffer[100];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    
    void* ptr1 = memory_resource.allocate(50, 8);
    EXPECT_NE(ptr1, nullptr);
    
    EXPECT_THROW(memory_resource.allocate(60, 8), bad_alloc);
    
    memory_resource.deallocate(ptr1, 50, 8);
    
    void* ptr2 = memory_resource.allocate(50, 8);
    EXPECT_NE(ptr2, nullptr);
    memory_resource.deallocate(ptr2, 50, 8);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}