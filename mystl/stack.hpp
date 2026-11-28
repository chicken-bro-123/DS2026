#ifndef STACK_HPP
#define STACK_HPP
#include <iostream>

template<typename T>
class Stack{
private:
    T* arr;
    int cap;
    int top_idx;
public:
    Stack(){
        cap = 10;
        arr = new T[cap];
        top_idx = -1;
    }

    ~Stack(){
        delete[] arr;
    }

    void push(const T& val){
        if(top_idx + 1 >= cap){
            cap *= 2;
            T* newarr = new T[cap];
            for(int i=0;i<=top_idx;i++)
                newarr[i]=arr[i];
            delete[] arr;
            arr = newarr;
        }
        arr[++top_idx] = val;
    }

    T top(){
        return arr[top_idx];
    }

    void pop(){
        if(!empty())
            top_idx--;
    }

    bool empty(){
        return top_idx == -1;
    }

    int size(){
        return top_idx + 1;
    }
};
#endif
