#include <iostream>
using namespace std;

// ===== Library classes =====
class Vehicle {
public:
    virtual void printVehicle() = 0; // pure virtual function
    virtual ~Vehicle() {} // Virtual destructor for proper cleanup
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

// ===== Client (user) class =====
class Client {

protected: 
	Vehicle* pVehicle;

public:

    Vehicle* getVehicle() {
        return pVehicle;
    }

    // Destructor ensures cleanup
    ~Client() {
        delete pVehicle;
    }
};


class TwoWheelerClient : public Client {
public:
    TwoWheelerClient() {
        pVehicle = new TwoWheeler();
    }
};

class FourWheelerClient : public Client {
public:
    FourWheelerClient() {
        pVehicle = new FourWheeler();
    }
};


// ===== Driver program =====
int main() {

	TwoWheelerClient client1;
	client1.getVehicle()->printVehicle();

    FourWheelerClient client2;
    client2.getVehicle()->printVehicle();

    return 0;
}


