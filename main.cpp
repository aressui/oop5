#include <iostream>
#include "include/allocator.h"
#include "include/queue.h"

using namespace std;

struct TestData {
    int id;
    string name;
    double value;
    
    TestData(int i, string n, double v) : id(i), name(n), value(v) {}
};

void test_int_queue() {
    cout << "Testing int queue" << endl;
    
    char buffer[512];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    auto alloc = pmr::polymorphic_allocator<int>(&memory_resource);
    
    CustomQueue<int> number_queue{alloc};
    
    for (int i = 1; i <= 3; i++) {
        number_queue.enqueue(i * 100);
    }
    
    cout << "size: " << number_queue.size() << endl;
    cout << "front: " << number_queue.front() << endl;
    cout << "back: " << number_queue.back() << endl;
    
    cout << "contents: ";
    for (const auto& num : number_queue) {
        cout << num << " ";
    }
    cout << endl;
    
    while (!number_queue.empty()) {
        cout << "dequeue: " << number_queue.front() << endl;
        number_queue.dequeue();
    }
}

void test_struct_queue() {
    cout << "Testing struct queue" << endl;
    
    char buffer[1024];
    FixedMapMemoryResource memory_resource(buffer, sizeof(buffer));
    auto alloc = pmr::polymorphic_allocator<TestData>(&memory_resource);
    
    CustomQueue<TestData> data_queue{alloc};
    
    data_queue.enqueue(TestData(1, "first", 10.5));
    data_queue.enqueue(TestData(2, "second", 20.5));
    
    cout << "queue contents:" << endl;
    for (const auto& item : data_queue) {
        cout << "id: " << item.id << " name: " << item.name << " value: " << item.value << endl;
    }
    
    while (!data_queue.empty()) {
        cout << "process: " << data_queue.front().name << endl;
        data_queue.dequeue();
    }
}

int main() {
    try {
        test_int_queue();
        test_struct_queue();
        
    } catch (const exception& e) {
        cout << "error: " << e.what() << endl;
        return 1;
    }

    return 0;
}