#ifndef DYN_ARR_CC
#define DYN_ARR_CC

#include "dyn_arr.h"
#include <cstdlib>
// #include <exception> //exception
#include <stdexcept> //invalid_argument
#include <iostream>

template<typename T>
DynamicArray<T>::DynamicArray(){
    this -> capacity = 8;
    this -> size = 0;
    this -> data = new T[this -> capacity];
    this -> fixed_capacity = false;
}

template<typename T>
DynamicArray<T>::DynamicArray(std::int64_t capacity){
    //this -> size = 0;
    // check if user is dumb
    if(capacity < 1) { 
        //throw std::exception(); //выкидываем исключения 
        throw std::invalid_argument("Capasity < 1");
    }
    this -> capacity = capacity;
    this -> data = new T[this -> capacity];
}

template<typename T>
DynamicArray<T>::~DynamicArray() { 
    //deallovate if located
    if(this -> data){
        delete[] this -> data;
    }
}

template<typename T>
void DynamicArray<T>::set_fixed_capacity(bool fixed){
    fixed_capacity = fixed;
}

template<typename T>
void DynamicArray<T>::push_back(T x){
    //reallocate memory
    //increase capasity
    //copy data
    //dealloc old
    //asign new to old
    if(size >= capacity){
        if(fixed_capacity){
            throw std::invalid_argument("DynamicArray capacity exceeded");
        }
        std::int64_t newcapacity = capacity * 2;
        T* tempArray = new T[newcapacity];
        for(int i = 0; i < capacity; ++i){
            tempArray[i] = this -> data[i];
        } 
        delete[] this->data;
        this-> data = tempArray;
        capacity = newcapacity;
    }

    data[size] = x; //последний занятый элемент   
    ++size;
    //data[size + 1] = x;
    //++size; 
}

template<typename T>
T DynamicArray<T>::add(std::int64_t idx1, std::int64_t idx2){
    if((idx1 > size || idx2 > size) || idx1 < 0 || idx2 < 0){
        throw std::invalid_argument("idx1 or idx2 out of range");
    }
    return data[idx1] + data[idx2];
}

template<typename T>
T DynamicArray<T>::max(){
    //if(size < 0){
    //    throw std::invalid_argument("Empty array");
    //}
    if(isEmpty()){
        throw std::invalid_argument("Empty array");
    }
    // float currentMax = -1e+38; //-1 * 10^38
    T currentMax = data[0];
    //float currentMax = std::numer::lower_limits<float>::lowerst();
    for(int i = 1; i < size; i++){
        if(data[i] >= currentMax){
            currentMax = data[i];
        }
    }
    return currentMax;
}

template<typename T>
T DynamicArray<T>::min(){
    //if(size < 0){
    //    throw std::invalid_argument("Empty array");
    //}
    if(isEmpty()){
        throw std::invalid_argument("Empty array");
    }
    // float currentMin = 1e+38; //-1 * 10^38
    T currentMin = data[0];
    //float currentMin = std::numer::lower_limits<float>::max();
    for(int i = 0; i < size; i++){
        if(data[i] <= currentMin){
            currentMin = data[i];
        }
    }
    return currentMin;
}

template<typename T>
void DynamicArray<T>::clear(){
    if (this-> data){
        delete[] this -> data; // освобождает память, но адрес остается
        this -> data = nullptr;  //здесь памяти нет
    }
    size = 0;
    capacity = 8;
}

template<typename T>
void DynamicArray<T>::reinitialize(){
    clear();
    data = new T[capacity](); //init with zeros
}

template<typename T>
void DynamicArray<T>::printData(){
    if(isEmpty()){
        return;
    }
    for(int i = 0; i < size; ++i){
        std::cout << data[i] << " ";
    }
    std::cout << std::endl;  
}

template<typename T>
T DynamicArray<T>::operator[](std::int64_t idx){
    if(isEmpty() || idx < 0 || idx > size){
        throw std::invalid_argument("Out of range");
    }
    return data[size - idx]; // Arabic operator[]
    //return data[idx];
}

template<typename T>
T DynamicArray<T>::operator()(){
    //size_t -1 -> 11111111111111111111111 -> 2**64-1
    if(isEmpty()){
        return T(0);
    }
    T sum = 0; 
    for(int i = 0; i < size; ++i){
        sum+=data[i];
    }
    return sum;
}

template<typename T>
DynamicArray<T>::DynamicArray(DynamicArray& other){
    this -> size = other.size;
    this -> capacity = other.capacity;
    //this -> data = new float[this -> capacity];
    if(this -> data){
        delete[] this -> data;
    }
    this -> data = new T[this -> capacity];
    for(int i = 0; i < size; i++){
        this -> data[i] = other.data[i];
    }
}

template<typename T>
T DynamicArray<T>::front(){
    if(isEmpty()){
        throw std::invalid_argument("Zero size");
    }
    return data[0];
}

template<typename T>
T DynamicArray<T>::back(){
    if(isEmpty()){
        throw std::invalid_argument("Zero size");
    }
    return data[size-1];
}

template<typename T>
void DynamicArray<T>::push_front(T val){
    if(size >= capacity){
        if(fixed_capacity){
            throw std::invalid_argument("DynamicArray capacity exceeded");
        }
        std::int64_t newcapacity  = capacity*2;
        T* tempArray = new T[newcapacity];

        for(int i = 0; i < size; ++i){
            tempArray[i + 1] = data[i];
        }
        delete[] data;
        data = tempArray;
        capacity = newcapacity;
    } else {
        for(int i = size; i > 0; --i){
            data[i] = data[i-1];
        }
    }
    data[0] = val;
    ++size;
}

template<typename T>
void DynamicArray<T>::insert(std::int64_t idx, T val){
    if(idx < 0 || idx > size){
        throw std::invalid_argument("Out of range");
    }

    if(size >= capacity and fixed_capacity){
        throw std::invalid_argument("DynamicArray capacity exceeded");
    }

    if(idx == 0){
        push_front(val);
        return;
    } else if(idx == size){
        push_back(val);
        return;
    }

    if(size >= capacity){
        std::int64_t newcapacity = capacity*2;
        T* tempArray = new T[newcapacity];

        for(int i = 0; i < idx; ++i){
            tempArray[i] = data[i];
        }
        tempArray[idx] = val;
        for(int i = idx; i < size; ++i){
            tempArray[i+1] = data[i];
        }

        delete[] data;
        data = tempArray;
        capacity = newcapacity;
    } else {
        for(int i = size; i > idx; --i){
            data[i] = data[i - 1];
        }
        data[idx] = val;
    }
    ++size;
}

template<typename T>
void DynamicArray<T>::Delete(std::int64_t idx){
    if(idx < 0 || idx >= size){
        throw std::invalid_argument("Invalid argument");
    }
    if(isEmpty()){
        throw std::invalid_argument("Zero size");
    }
    for(int i = idx; i < size-1; i++){
        data[i] = data[i+1];
    }
    --size;
}

template<typename T>
void DynamicArray<T>::erase_after(std::int64_t idx){
    if(isEmpty()){
        throw std::invalid_argument("Zero size");
    } else if(idx < 0 || idx >= size - 1){
        throw std::invalid_argument("Out of range");
    }
    size = idx + 1;
}

template<typename T>
void DynamicArray<T>::increase_capacity(std::int64_t newcapacity){
    if(newcapacity <= capacity){
        throw std::invalid_argument("New capacity should be more then capacity");
    }
    
    T* tempArray = new T[newcapacity];
    for(int i = 0; i < size; ++i){
        tempArray[i] = data[i];
    }

    delete[] data;
    data = tempArray;
    capacity = newcapacity;
}

template<typename T>
void DynamicArray<T>::decrease_capacity(std::int64_t newcapacity){
    if(isEmpty()){
        throw std::invalid_argument("Zero size");
    }

    T* tempArray = new T[newcapacity];

    if(newcapacity < size){
        for(int i = 0; i < newcapacity; ++i){
            tempArray[i] = data[i];
        }
    } else {
        for(int i = 0; i < size; ++i){
            tempArray[i] = data[i];
        }
    }

    delete[] data;
    data = tempArray;
    capacity = newcapacity;
}

template<typename T>
std::int64_t DynamicArray<T>::get_size(){
    return size;
}

template<typename T>
std::int64_t DynamicArray<T>::get_capacity(){
    return capacity;
}



template class DynamicArray<int>;
template class DynamicArray<double>;
template class DynamicArray<char>;
template class DynamicArray<float>;

#endif //DYN_ARR_CC