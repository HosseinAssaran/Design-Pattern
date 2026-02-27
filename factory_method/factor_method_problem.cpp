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
	virtual Vehicle* createVehicle() = 0;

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
protected:
    Vehicle* createVehicle() {
        return new TwoWheeler();
    }

public:
    TwoWheelerClient() {
        pVehicle = createVehicle(); // safe — now we're in derived class constructor
    }
};

class FourWheelerClient : public Client {

protected:
    Vehicle* createVehicle() {
        return new FourWheeler();
    }

public:
    FourWheelerClient() {
        pVehicle = createVehicle();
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


