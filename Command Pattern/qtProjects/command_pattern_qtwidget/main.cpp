#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QString>
#include <memory>

// ----- Command Interface -----
class Command {
public:
    virtual ~Command() {}
    virtual void execute() = 0;
};

// ----- Receiver -----
class Light {
public:
    void turnOn(QLabel* label) {
        label->setText("Light is ON 💡");
    }
    void turnOff(QLabel* label) {
        label->setText("Light is OFF -");
    }
};

// ----- Concrete Commands -----
class TurnOnCommand : public Command {
public:
    TurnOnCommand(Light* light, QLabel* label) : light(light), label(label) {}
    void execute() override {
        light->turnOn(label);
    }
private:
    Light* light;
    QLabel* label;
};

class TurnOffCommand : public Command {
public:
    TurnOffCommand(Light* light, QLabel* label) : light(light), label(label) {}
    void execute() override {
        light->turnOff(label);
    }
private:
    Light* light;
    QLabel* label;
};

// ----- Invoker (Qt Widget Example) -----
class CommandButton : public QPushButton {
    Q_OBJECT
public:
    CommandButton(const QString& text, std::shared_ptr<Command> command, QWidget* parent = nullptr)
        : QPushButton(text, parent), command(command)
    {
        connect(this, &QPushButton::clicked, this, &CommandButton::onClicked);
    }

private slots:
    void onClicked() {
        if (command) command->execute();
    }

private:
    std::shared_ptr<Command> command;
};

// ----- Main App -----
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setStyleSheet("background-color: blue;");

    QVBoxLayout layout(&window);

    QLabel* statusLabel = new QLabel("Light is OFF -");
    Light light;

    auto onCommand = std::make_shared<TurnOnCommand>(&light, statusLabel);
    auto offCommand = std::make_shared<TurnOffCommand>(&light, statusLabel);

    CommandButton* btnOn = new CommandButton("Turn ON", onCommand);
    CommandButton* btnOff = new CommandButton("Turn OFF", offCommand);

    layout.addWidget(statusLabel);
    layout.addWidget(btnOn);
    layout.addWidget(btnOff);

    window.setWindowTitle("Command Pattern Example");
    window.show();

    return app.exec();
}

#include "main.moc"
