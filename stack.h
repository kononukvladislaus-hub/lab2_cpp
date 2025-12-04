#ifndef STACK_H
#define STACK_H

#include <iostream>
#include "dyn_arr.h"

template<typename T>
class Stack : private DynamicArray<T>{
private:
    std::int64_t max_size;
    using DynamicArray<T>::push_front;
    using DynamicArray<T>::front;
    using DynamicArray<T>::get_size;
    using DynamicArray<T>::Delete;
    using DynamicArray<T>::set_fixed_capacity;
public:
    Stack(std::int64_t max_size = 10); // default ctor
    void push(T x);
    T top();
    T pop();
    bool isEmpty();
    std::int64_t size();
};

#endif // STACK_H