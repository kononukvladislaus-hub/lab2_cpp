#ifndef QUEUE_CC
#define QUEUE_CC

#include "queue.h"
#include <cstdlib>
#include <stdexcept> //invalid_argument
#include <iostream>

template<typename T>
Queue<T>::Queue(std::int64_t max_size) : 
    instack(max_size), outstack(max_size) {  
    if(max_size < 1){
        throw std::invalid_argument("Queue size must be at least 1");
    }
}

template<typename T>
bool Queue<T>::isEmpty(){
    return instack.isEmpty() && outstack.isEmpty();
}

// template<typename T>
// void Queue<T>::transfer(){
//     while(!instack.isEmpty()){
//         outstack.push(instack.pop());
//     }
// }

template<typename T>
void Queue<T>::enqueue(T x){
    instack.push(x);
}

template<typename T>
T Queue<T>::dequeue(){
    if(isEmpty()){
        throw std::invalid_argument("Queue is empty");
    }

    if(outstack.isEmpty()){
        while(!instack.isEmpty()){
            outstack.push(instack.pop());
        }
    }

    return outstack.pop();
}

template<typename T>
std::int64_t Queue<T>::size(){
    return outstack.size() + instack.size();
}

template class Queue<int>;
template class Queue<double>;
template class Queue<char>;
template class Queue<float>;

#endif //QUEUE_CC