#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include "dyn_arr.h"
#include "stack.h"

template<typename T>
class Queue{ //: private Stack<T>
private:
    Stack<T> instack;
    Stack<T> outstack;

    // using Stack<T>::push;  
    // using Stack<T>::pop;
    // using Stack<T>::top;
public:
    Queue(std::int64_t max_size = 10);
    void enqueue(T x);
    T dequeue();
    std::int64_t size();
    bool isEmpty();
};

// #include "queue.cc"

#endif //QUEUE_H