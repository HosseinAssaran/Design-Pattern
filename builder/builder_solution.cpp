#include <iostream>
#include <vector>
#include <cstdint>
#include <string>

// Product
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

// Abstract Builder
class PacketBuilder {
protected:
    Packet packet;
public:
    virtual void addHeader() = 0;
    virtual void addPayload(const std::string& payload) = 0;
    virtual void addFooter() = 0;
    Packet getResult() { return packet; }
    virtual ~PacketBuilder() = default;
};

// Concrete Builder #1: Simple Packet
class SimplePacketBuilder : public PacketBuilder {
public:
    void addHeader() override { packet.data.push_back(0xAA); }
    void addPayload(const std::string& payload) override {
        packet.data.insert(packet.data.end(), payload.begin(), payload.end());
    }
    void addFooter() override { packet.data.push_back(0xFF); }
};

// Concrete Builder #2: Secure Packet with checksum
class SecurePacketBuilder : public PacketBuilder {
private:
    uint8_t checksum = 0;
public:
    void addHeader() override { packet.data.push_back(0xAB); }
    void addPayload(const std::string& payload) override {
        for (auto c : payload) {
            packet.data.push_back(c);
            checksum ^= c; // simple XOR checksum
        }
        packet.data.push_back(checksum);
    }
    void addFooter() override {
        packet.data.push_back(0xFE);
    }
};

// Director
class PacketDirector {
public:
    Packet createPacket(PacketBuilder& builder, const std::string& payload) {
        builder.addHeader();
        builder.addPayload(payload);
        builder.addFooter();
        return builder.getResult();
    }
};

int main() {
    PacketDirector director;

    SimplePacketBuilder simpleBuilder;
    Packet simplePkt = director.createPacket(simpleBuilder, "HELLO");
    simplePkt.print();

    SecurePacketBuilder secureBuilder;
    Packet securePkt = director.createPacket(secureBuilder, "HELLO");
    securePkt.print();
}
