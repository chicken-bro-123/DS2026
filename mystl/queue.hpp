#ifndef MYSTL_QUEUE_HPP
#define MYSTL_QUEUE_HPP
namespace mystl {
template<typename T>
class Queue {
private:
    T* buf;
    size_t cap;
    size_t front_idx;
    size_t rear_idx;
public:
    Queue();
    ~Queue();
    void enqueue(const T& val);
    T dequeue();
    bool empty() const;
};
}
#endif
