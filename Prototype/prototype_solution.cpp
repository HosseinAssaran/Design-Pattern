#include <iostream>
#include <string>
using namespace std;

// Base Prototype
class Enemy {
public:
    virtual Enemy* clone() const = 0;  // Pure virtual clone
    virtual void show() const = 0;
    virtual ~Enemy() {}
};

// Concrete Prototype
class Orc : public Enemy {
    string name;
    int health;
    int attack;
public:
    Orc(string n, int h, int a) : name(n), health(h), attack(a) {}
    
    Enemy* clone() const override {
        return new Orc(*this); // Copy constructor
    }

    void show() const override {
        cout << name << " [HP: " << health << ", ATK: " << attack << "]\n";
    }
};

class Troll : public Enemy {
    string name;
    int health;
    int attack;
public:
    Troll(string n, int h, int a) : name(n), health(h), attack(a) {}
    
    Enemy* clone() const override {
        return new Troll(*this);
    }

    void show() const override {
        cout << name << " [HP: " << health << ", ATK: " << attack << "]\n";
    }
};

int main() {
    // Create prototypes
    Enemy* orcPrototype = new Orc("Orc", 100, 20);
    Enemy* trollPrototype = new Troll("Troll", 150, 25);

    // Spawn by cloning
    Enemy* orc1 = orcPrototype->clone();
    Enemy* orc2 = orcPrototype->clone();
    Enemy* troll1 = trollPrototype->clone();

    orc1->show();
    orc2->show();
    troll1->show();

    // Cleanup
    delete orcPrototype;
    delete trollPrototype;
    delete orc1;
    delete orc2;
    delete troll1;

    return 0;
}

