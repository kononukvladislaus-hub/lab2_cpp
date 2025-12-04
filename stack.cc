#ifndef STACK_CC
#define STACK_CC

#include "stack.h"
#include <cstdlib>
#include <stdexcept> //invalid_argument
#include <iostream>

template<typename T>
Stack<T>::Stack(std::int64_t max_size) : max_size(max_size) { 
    if (max_size < 1) {
        throw std::invalid_argument("Stack size must be at least 1");
    }
    set_fixed_capacity(true);
    if(max_size > this -> get_capacity()){
        this -> increase_capacity(max_size);
    }
}

template<typename T>
bool Stack<T>::isEmpty(){
    return get_size() == 0;
}

template<typename T>
void Stack<T>::push(T x){
    if(get_size() >= max_size){
        throw std::overflow_error("Stack overflow");
    }
    push_front(x);
}

template<typename T>
T Stack<T>::top(){
    if(isEmpty()){
        throw std::invalid_argument("Stack is empty");
    }
    return front();
}

template<typename T>
T Stack<T>::pop(){
    if(isEmpty()){
        throw std::invalid_argument("Stack is empty");
    }
    T number = front();
    Delete(0);
    return number;
}

template<typename T>
std::int64_t Stack<T>::size(){
    return get_size();
}

template class Stack<int>;
template class Stack<double>;
template class Stack<char>;
template class Stack<float>;

#endif //STACK_CC