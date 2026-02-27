#include <iostream>
#include <vector>
#include <string>

class Mediator
{
public:
    virtual void sendMessage(const std::string &msg,
                             class User *sender) = 0;
};

class User
{
    Mediator *mediator;

public:
    std::string name;

    User(const std::string &name, Mediator *mediator)
        : name(name), mediator(mediator) {}

    void send(const std::string &msg)
    {
        mediator->sendMessage(msg, this);
    }

    void receive(const std::string &from,
                 const std::string &msg)
    {
        std::cout << from << "-->"
                  << name << ": "
                  << msg << std::endl;
    }
};

class ChatRoom : public Mediator
{
    std::vector<User *> users;

public:
    void addUser(User *user)
    {
        users.push_back(user);
    }

    void sendMessage(const std::string &msg,
                     User *sender) override
    {
        for (auto user : users)
        {
            if (user != sender)
            {
                user->receive(sender->name, msg);
            }
        }
    }
};

int main()
{
    ChatRoom chatRoom;

    User alice("Alice", &chatRoom);
    User bob("Bob", &chatRoom);
    User charlie("Charlie", &chatRoom);

    chatRoom.addUser(&alice);
    chatRoom.addUser(&bob);
    chatRoom.addUser(&charlie);

    alice.send("Hello everyone");
    bob.send("Hi Alice and Charlie");
    charlie.send("Hey Alice and Bob");

    return 0;
}