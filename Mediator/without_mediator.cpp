#include <iostream>
#include <vector>
#include <string>

class User;

class User {
public:
    std::string name;
    std::vector<User*> contacts;

    User(const std::string& name) : name(name) {}

    void addContact(User* user) {
        contacts.push_back(user);
    }

    void sendMessage(const std::string& msg) {
        for (auto user : contacts) {
            user->receiveMessage(name, msg);
        }
    }

    void receiveMessage(const std::string& from, const std::string& msg) {
        std::cout << from << "-->"
                  << name << ": "
                  << msg << std::endl;
    }
};

int main() {
    User alice("Alice");
    User bob("Bob");
    User charlie("Charlie");

    // Everyone must know everyone
    alice.addContact(&bob);
    alice.addContact(&charlie);

    bob.addContact(&alice);
    bob.addContact(&charlie);

    charlie.addContact(&alice);
    charlie.addContact(&bob);

    alice.sendMessage("Hello everyone");
    bob.sendMessage("Hi Alice and Charlie");
    charlie.sendMessage("Hey Alice and Bob");

    return 0;
}