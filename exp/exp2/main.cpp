#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <array>
#include <cctype>
#include <sstream>

#include "../../mystl/binary_tree.hpp"
#include "../../mystl/priority_queue.hpp"
#include "../../mystl/bitmap.hpp"

using namespace std;
using namespace mystl;
using CodeTable = array<string,26>;

void buildCodeTable(HuffmanNode* p, string cur, CodeTable& table)
{
    if(!p) return;
    if(p->ch != '\0'){
        int idx = p->ch - 'a';
        table[idx] = cur.empty() ? "0" : cur;
        return;
    }
    buildCodeTable(p->left, cur + "0", table);
    buildCodeTable(p->right, cur + "1", table);
}

HuffmanNode* buildHuffTree(const array<size_t,26>& freq)
{
    MinHeap heap;
    for(int i = 0; i < 26; i++){
        if(freq[i] > 0){
            heap.push(new HuffmanNode('a' + i, freq[i]));
        }
    }
    if(heap.empty()) return nullptr;

    while(!heap.empty() && heap.data.size() > 1){
        auto l = heap.top(); heap.pop();
        auto r = heap.top(); heap.pop();
        auto parent = new HuffmanNode('\0', l->freq + r->freq);
        parent->left = l;
        parent->right = r;
        heap.push(parent);
    }
    return heap.top();
}

string filterText(const string& in)
{
    string out;
    for(char c : in){
        if(isalpha(c)){
            out += static_cast<char>(tolower(c));
        }
    }
    return out;
}

array<size_t,26> countFreq(const string& text)
{
    array<size_t,26> freq{};
    memset(freq.data(), 0, sizeof(freq));
    for(char ch : text){
        if(ch >= 'a' && ch <= 'z'){
            freq[ch - 'a']++;
        }
    }
    return freq;
}

bool encode(const string& text, const CodeTable& table, BitMap& outBits)
{
    outBits.clear();
    for(char ch : text){
        int idx = ch - 'a';
        const string& code = table[idx];
        if(code.empty()){
            cerr << "[ERROR]码表未收录字符：" << ch << endl;
            return false;
        }
        for(char bitCh : code){
            outBits.appendBit(bitCh == '1' ? 1 : 0);
        }
    }
    return true;
}

string decode(const BitMap& bits, HuffmanNode* root)
{
    string res;
    if(!root) return res;
    if(!root->left && !root->right){
        for(size_t i = 0; i < bits.getValidBits(); i++){
            res += root->ch;
        }
        return res;
    }
    HuffmanNode* cur = root;
    for(size_t i = 0; i < bits.getValidBits(); i++){
        int b = bits.getBit(i);
        cur = (b == 0) ? cur->left : cur->right;
        if(!cur) break;
        if(!cur->left && !cur->right){
            res += cur->ch;
            cur = root;
        }
    }
    return res;
}

string readWholeFile(const string& path)
{
    ifstream fs(path, ios::in);
    if(!fs.is_open()){
        cerr << "无法打开文件:" << path << endl;
        return "";
    }
    stringstream buf;
    buf << fs.rdbuf();
    return buf.str();
}

void demoCase(const string& corpusRaw, const string& plainRaw)
{
    cout << "===== 语料：" << corpusRaw << "，待编码：" << plainRaw << " =====\n";
    string corpus = filterText(corpusRaw);
    string plain  = filterText(plainRaw);

    auto freq = countFreq(corpus);
    auto tree = buildHuffTree(freq);
    CodeTable tbl{};
    if(tree) buildCodeTable(tree, "", tbl);

    cout << "【频数 & 码表】\n";
    for(int i = 0; i < 26; ++i){
        if(freq[i] > 0){
            cout << char('a'+i) << " freq=" << freq[i] << " code=" << tbl[i] << "\n";
        }
    }

    BitMap bits;
    bool ok = encode(plain, tbl, bits);
    if(!ok){
        destroyHuffmanTree(tree);
        return;
    }
    cout << "编码位串：";
    bits.printBits(cout);
    cout << "\n有效位数=" << bits.getValidBits() << "\n";

    string decoded = decode(bits, tree);
    cout << "解码文本：" << decoded << "\n";
    cout << "校验结果：" << (plain == decoded ? "OK" : "FAIL") << "\n\n";

    destroyHuffmanTree(tree);
}

int main()
{
    cout << "======== DS2026 exp2 Huffman编解码 ========\n";
    demoCase("aaabbc", "aaabbc");
    demoCase("aaaa", "aa");
    return 0;
}
