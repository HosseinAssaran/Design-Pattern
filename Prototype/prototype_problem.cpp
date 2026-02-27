#include <iostream>
#include <string>
using namespace std;

class Enemy {
public:
    string name;
    int health;
    int attack;

    Enemy(string n, int h, int a) : name(n), health(h), attack(a) {}
    
    void show() {
        cout << name << " [HP: " << health << ", ATK: " << attack << "]\n";
    }
};

int main() {
    // Creating enemies manually each time
    Enemy orc("Orc", 100, 20);
    Enemy troll("Troll", 150, 25);
    
    // Spawning a copy means writing the same initialization code again
    Enemy orc2("Orc", 100, 20);   // Duplicate code
    Enemy troll2("Troll", 150, 25); // Duplicate code
    
    orc.show();
    orc2.show();
    troll.show();
    troll2.show();

    return 0;
}

