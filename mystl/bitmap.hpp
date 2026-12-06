#pragma once
#include <vector>
#include <cstdint>
#include <ostream>
#include <cassert>

namespace mystl {

class BitMap {
private:
    std::vector<uint8_t> bytes;
    size_t validBits{0};
public:
    BitMap() = default;

    void appendBit(int bit) {
        size_t byteIdx = validBits / 8;
        size_t bitOff = validBits % 8;
        if (byteIdx >= bytes.size()) {
            bytes.push_back(0);
        }
        if (bit) {
            bytes[byteIdx] |= (1 << (7 - bitOff));
        } else {
            bytes[byteIdx] &= ~(1 << (7 - bitOff));
        }
        validBits++;
    }

    int getBit(size_t pos) const {
        assert(pos < validBits);
        size_t byteIdx = pos / 8;
        size_t bitOff = pos % 8;
        return ( (bytes[byteIdx] >> (7 - bitOff)) & 1 );
    }

    size_t getValidBits() const { return validBits; }

    void printBits(std::ostream& os) const {
        for(size_t i = 0; i < validBits; i++){
            os << getBit(i);
        }
    }

    void clear() {
        bytes.clear();
        validBits = 0;
    }
};

}
