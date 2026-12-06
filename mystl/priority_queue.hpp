#pragma once
#include <vector>
#include <cassert>
#include "binary_tree.hpp"

namespace mystl {
class MinHeap {
private:
    std::vector<HuffmanNode*> data;

    void swim(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;
            if (data[parent]->freq <= data[idx]->freq) break;
            std::swap(data[parent], data[idx]);
            idx = parent;
        }
    }

    void sink(int idx) {
        int n = static_cast<int>(data.size());
        while (true) {
            int l = idx * 2 + 1;
            int r = idx * 2 + 2;
            int small = idx;
            if (l < n && data[l]->freq < data[small]->freq) small = l;
            if (r < n && data[r]->freq < data[small]->freq) small = r;
            if (small == idx) break;
            std::swap(data[idx], data[small]);
            idx = small;
        }
    }

public:
    bool empty() const {
        return data.empty();
    }

    void push(HuffmanNode* node) {
        data.push_back(node);
        swim(static_cast<int>(data.size() - 1));
    }

    HuffmanNode* top() const {
        assert(!empty());
        return data[0];
    }

    void pop() {
        assert(!empty());
        data[0] = data.back();
        data.pop_back();
        sink(0);
    }
};
}
