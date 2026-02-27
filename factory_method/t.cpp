#include <iostream>
using namespace std;

// ===== Library classes =====
class Vehicle {
public:
    virtual void printVehicle() = 0;
    virtual ~Vehicle() {}
};

class TwoWheeler : public Vehicle {
public:
    void printVehicle() {
        cout << "I am two wheeler" << endl;
    }
};

class FourWheeler : public Vehicle {
public:
    void printVehicle() {
        cout << "I am four wheeler" << endl;
    }
};

// ===== Client base class (Factory Method here) =====
class Client {
protected:
    Vehicle* pVehicle;

    // Factory Method — to be overridden in subclasses
    virtual Vehicle* createVehicle() = 0;

public:
    Client() {
        pVehicle = createVehicle(); // create product here
    }

    Vehicle* getVehicle() {
        return pVehicle;
    }

    virtual ~Client() {
        delete pVehicle;
    }
};

// ===== Concrete Clients =====
class TwoWheelerClient : public Client {
protected:
    Vehicle* createVehicle() {
        return new TwoWheeler();
    }
};

class FourWheelerClient : public Client {
protected:
    Vehicle* createVehicle() {
        return new FourWheeler();
    }
};

// ===== Driver program =====
int main() {
    // No if/else needed — just choose the right Client subclass
    TwoWheelerClient client1;
    client1.getVehicle()->printVehicle();

    FourWheelerClient client2;
    client2.getVehicle()->printVehicle();

    return 0;
}


