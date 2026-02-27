#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class TemperatureObserver
{
public:
    virtual void onTemperatureChanged(float temp) = 0;
    virtual ~TemperatureObserver() = default;
};

class TemperatureSensor
{
public:
    void attach(TemperatureObserver *observer)
    {
        observers.push_back(observer);
    }

    void detach(TemperatureObserver *observer)
    {
        observers.erase(remove(observers.begin(), observers.end(), observer), observers.end());
    }

    void setTemperature(float temp)
    {
        temperature = temp;
        notify();
    }

private:
    void notify()
    {
        for (auto *observer : observers)
        {
            observer->onTemperatureChanged(temperature);
        }
    }

    float temperature;
    std::vector<TemperatureObserver *> observers;
};

class DisplayModule : public TemperatureObserver
{
public:
    void onTemperatureChanged(float temp) override
    {
        cout << "Displaying temperature: " << temp << endl;
    }
};

class FanController : public TemperatureObserver
{
public:
    void onTemperatureChanged(float temp) override
    {
        if (temp > 40.0f)
        {
            cout << "Turning fan ON" << endl;
        }
        else
        {
            cout << "Turning fan OFF" << endl;
        }
    }
};

class Logger : public TemperatureObserver
{
public:
    void onTemperatureChanged(float temp) override
    {
        cout << "Logging temperature: " << temp << endl;
    }
};

int main (){
    TemperatureSensor sensor;

    DisplayModule display;
    FanController fan;
    Logger logger;

    sensor.attach(&display);
    sensor.attach(&fan);
    sensor.attach(&logger);

    sensor.setTemperature(35.0f);
    sensor.setTemperature(45.0f);
}
