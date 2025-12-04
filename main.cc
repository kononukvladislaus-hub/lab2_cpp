#include <iostream>
// #include "dyn_arr.cc"
// #include "stack.cc"
// #include "queue.cc"
#include "dyn_arr.h"
#include "stack.h"
#include "queue.h"
#include <stdexcept>

// template<typename T> class DynamicArray;
// template<typename T> class Stack;
// template<typename T> class Queue;

//для запуска: g++ -std=c++11 -o lab2 main.cc dyn_arr.cc stack.cc queue.cc -o app


template<typename T>
void test_stack(){
    // std::cout << "Stack test" << std::endl;
    Stack<T> stack(10); //max_size
    
    if(stack.isEmpty()){
        std::cout << "Stack is empty, size: " << stack.size() << std::endl;
    } else {
        std::cout << "Stack isn't empty, size: " << stack.size() << std::endl;
    }
    stack.push(10);
    stack.push(20);
    stack.push(30);
    std::cout << "Add 10, 20, 30" << std::endl;
    
    std::cout << "Top: " << stack.top() << std::endl;
    std::cout << "First pop: " << stack.pop() << std::endl;
    std::cout << "Second pop: " << stack.pop() << std::endl;
    std::cout << "Result size: " << stack.size() << std::endl;
}

template<typename T>
void test_queue(){
    Queue<T> queue(10);
    if(queue.isEmpty()){
        std::cout << "Queue is empty, size: " << queue.size() << std::endl;
    } else {
        std::cout << "Queue isn't empty, size: " << queue.size() << std::endl;
    }

    queue.enqueue(11.1);
    queue.enqueue(22.2);
    queue.enqueue(33.3);
    queue.enqueue(44.4);
    std::cout << "Add 11.1, 22.2, 33.3, 44.4" << std::endl;

    std::cout << "First dequeue: " << queue.dequeue() << std::endl;
    std::cout << "Second dequeue: " << queue.dequeue() << std::endl;
    std::cout << "Result size: " << queue.size() << std::endl;
}

template<typename T>
void test_stack_overflow(){
    Stack<T> stack_overflow(10);
    std::cout << "If the terminal writes 'stack overflow', then the stack is full " << std::endl;
    for(int i = 0; i < 20; i++){
        stack_overflow.push(i);
    }
    
}

// template<typename T>
// void test(){
//     std::cout << std::string(40, '-') << " LAB 2 OF KONONYUK "<< std::string(40, '-') << std::endl;
//     // std::cout << std::string(40, '-') << "LAB 2 OF KONONYUK" << std::string(40, '-') << std::endl;//max_size //max_size
//     std::cout << std::string(10, '-') <<  "Stack test" << std::string(10, '-') << std::endl;
//     test_stack<T>();
//     std::cout << std::string(10, '-') << "Queue test" << std::string(10, '-') << std::endl;
//     test_queue<T>();
//     std::cout << std::string(10, '-') << "Stack overflow test" << std::string(10, '-') << std::endl; 
//     test_stack_overflow<T>();
// }


int main(){
    std::cout << std::string(40, '-') << " LAB 2 OF KONONYUK "<< std::string(40, '-') << std::endl;
    // std::cout << std::string(40, '-') << "LAB 2 OF KONONYUK" << std::string(40, '-') << std::endl;//max_size //max_size
    std::cout << std::string(10, '-') <<  "Stack<int> test" << std::string(10, '-') << std::endl;
    test_stack<int>();
    std::cout << std::string(10, '-') << "Queue<double> test" << std::string(10, '-') << std::endl;
    test_queue<double>();
    std::cout << std::string(10, '-') << "Stack overflow test" << std::string(10, '-') << std::endl; 
    test_stack_overflow<int>();
    return 0;
}