#include <iostream>
using namespace std;

class DisplayModule {
public:
    void update(float temp) {
        cout << "Displaying temperature: " << temp << endl;
    }
};

class FanController {
public:
    void update(float temp) {
        if (temp > 40.0f) {
            cout << "Turning fan ON" << endl;
        } else {
            cout << "Turning fan OFF" << endl;
        }
    }
};


class Logger {
public:
    void update(float temp) {
        cout << "Logging temperature: " << temp << endl;
    }
};

class TemperatureSensor {
public:
    TemperatureSensor(DisplayModule* display,
                      FanController* fan,
                      Logger* logger)
        : display(display), fan(fan), logger(logger) {}

    void setTemperature(float temp) {
        temperature = temp;

        // Direct calls (tight coupling)
        display->update(temp);
        fan->update(temp);
        logger->update(temp);
    }

private:
    float temperature;
    DisplayModule* display;
    FanController* fan;
    Logger* logger;
};

int main() {
    DisplayModule display;
    FanController fan;
    Logger logger;

    TemperatureSensor sensor(&display, &fan, &logger);

    // Simulate temperature changes
    sensor.setTemperature(35.0f);
    sensor.setTemperature(45.0f);

    return 0;
}