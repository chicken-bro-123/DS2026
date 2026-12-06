#pragma once
#include <vector>
#include <cassert>
#include "binary_tree.hpp"

namespace Mystl {
class MinHeapHuff {
private:
    std::vector<HuffmanNode*> arr;
    void swim(size_t idx) {
        while (idx > 0) {
            size_t p = (idx - 1) / 2;
            if (arr[p]->freq <= arr[idx]->freq) break;
            std::swap(arr[p], arr[idx]);
            idx = p;
        }
    }
    void sink(size_t idx) {
        size_t n = arr.size();
        while (true) {
            size_t l = idx * 2 + 1;
            size_t r = idx * 2 + 2;
            size_t small = idx;
            if (l < n && arr[l]->freq < arr[small]->freq) small = l;
            if (r < n && arr[r]->freq < arr[small]->freq) small = r;
            if (small == idx) break;
            std::swap(arr[idx], arr[small]);
            idx = small;
        }
    }
public:
    bool empty() const { return arr.empty(); }
    size_t size() const { return arr.size(); }
    void push(HuffmanNode* node) {
        arr.push_back(node);
        swim(arr.size() - 1);
    }
    HuffmanNode* pop() {
        assert(!empty());
        auto top = arr[0];
        arr[0] = arr.back();
        arr.pop_back();
        sink(0);
        return top;
    }
    HuffmanNode* top() const {
        assert(!empty());
        return arr[0];
    }
};
}
