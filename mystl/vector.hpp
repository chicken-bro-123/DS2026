#pragma once
#include <cstddef>
#include <utility>
#include <cmath>

namespace mystl {

template<typename T>
class vector {
private:
    T* m_data;
    size_t m_size;
    size_t m_capacity;

    void reallocate(size_t newCap) {
        T* newBuf = new T[newCap];
        for(size_t i=0; i<m_size; ++i) {
            newBuf[i] = m_data[i];
        }
        delete[] m_data;
        m_data = newBuf;
        m_capacity = newCap;
    }
public:
    vector() : m_data(nullptr), m_size(0), m_capacity(0) {}
    explicit vector(size_t n) : m_size(n), m_capacity(n) {
        m_data = new T[n];
    }
    ~vector() { delete[] m_data; }

    vector(const vector& other) {
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        m_data = new T[m_capacity];
        for(size_t i=0;i<m_size;i++) m_data[i]=other.m_data[i];
    }
    vector& operator=(const vector& other) {
        if(this==&other) return *this;
        delete[] m_data;
        m_size=other.m_size;
        m_capacity=other.m_capacity;
        m_data=new T[m_capacity];
        for(size_t i=0;i<m_size;i++) m_data[i]=other.m_data[i];
        return *this;
    }

    T& operator[](size_t idx) { return m_data[idx]; }
    const T& operator[](size_t idx) const { return m_data[idx]; }

    size_t size() const noexcept { return m_size; }
    size_t capacity() const noexcept { return m_capacity; }
    bool empty() const noexcept { return m_size==0; }

    void reserve(size_t newCap) {
        if(newCap>m_capacity) reallocate(newCap);
    }
    void resize(size_t n) {
        if(n>m_capacity) reallocate(n);
        m_size = n;
    }
    void push_back(const T& val) {
        if(m_size >= m_capacity) {
            size_t nc = m_capacity ? m_capacity*2 : 4;
            reallocate(nc);
        }
        m_data[m_size++] = val;
    }
    void clear() { m_size = 0; }

    T* begin() noexcept { return m_data; }
    T* end() noexcept { return m_data + m_size; }
    const T* begin() const noexcept { return m_data; }
    const T* end() const noexcept { return m_data + m_size; }
};

}
