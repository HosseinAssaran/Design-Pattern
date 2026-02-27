#include <iostream>
#include <vector>
#include <cstdint>
#include <string>

class Packet {
public:
    std::vector<uint8_t> data;

    void print() const {
        std::cout << "Packet: ";
        for (auto b : data)
            std::cout << std::hex << (int)b << " ";
        std::cout << std::dec << std::endl;
    }
};

Packet createSimplePacket(uint8_t header, const std::string& payload, uint8_t footer) {
    Packet p;
    p.data.push_back(header);
    p.data.insert(p.data.end(), payload.begin(), payload.end());
    p.data.push_back(footer);
    return p;
}

int main() {
    Packet pkt = createSimplePacket(0xAA, "HELLO", 0xFF);
    pkt.print();
}
