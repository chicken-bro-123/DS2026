#pragma once
#include <cstdint>

namespace mystl {
struct HuffmanNode {
    char ch;
    size_t freq;
    HuffmanNode* left;
    HuffmanNode* right;
    HuffmanNode(char c = '\0', size_t f = 0)
        : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

inline void destroyHuffmanTree(HuffmanNode* root) {
    if (!root) return;
    destroyHuffmanTree(root->left);
    destroyHuffmanTree(root->right);
    delete root;
}
}
