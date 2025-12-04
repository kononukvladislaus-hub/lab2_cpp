#ifndef DYN_ARR_H //include guards
#define DYN_ARR_H

#include <cstdint>

// size_t = unsigned long long

template<typename T>
class DynamicArray{
private:
    T* data;
    std::int64_t size = 0; //actual
    std::int64_t capacity; //max 
    bool isEmpty(){
        return size == 0;
    }
    bool fixed_capacity = false;
public:
    DynamicArray(); //default ctor
    DynamicArray(int64_t capacity); //parametrized ctor
    DynamicArray(DynamicArray& other);

    void push_back(T x);
    T add(std::int64_t idx1, std::int64_t idx2);
    T max();
    T min();

    void clear(); // deallocate the data
    void reinitialize(); // restore of defaults
    void printData();

    T operator[](std::int64_t idx);
    T operator()(); //summa

    T front(); 
    T back();
    void push_front(T val);
    void insert(std::int64_t idx, T val);
    void Delete(std::int64_t idx);
    void erase_after(std::int64_t idx);
    void increase_capacity(std::int64_t newcapacity);
    void decrease_capacity(std::int64_t newcapacity);

    std::int64_t get_size();
    std::int64_t get_capacity();

    void set_fixed_capacity(bool fixed);

    ~DynamicArray(); //destructor, очистка памяти структуры
    // в момент выхода из области видимости


};


// #include "dyn_arr.cc"

#endif // DYN_ARR_H