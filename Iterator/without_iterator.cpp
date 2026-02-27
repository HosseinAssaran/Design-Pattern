#include <iostream>

class SensorData {
public:
    void add(int value) {
        if (size < MAX) {
            data[size++] = value;
        }
    }

    int get(int index) const {
        return data[index];
    }

    int count() const {
        return size;
    }

private:
    static constexpr int MAX = 10;
    int data[MAX];
    int size = 0;
};

int main() {
    SensorData sensors;
    sensors.add(25);
    sensors.add(30);
    sensors.add(28);

    for (int i = 0; i < sensors.count(); ++i) {
        std::cout << "Sensor value: " << sensors.get(i) << std::endl;
    }
}