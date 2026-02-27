#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>
#include <QString>


class Command : public QObject {
    Q_OBJECT
public:
    explicit Command(QObject* parent = nullptr) : QObject(parent) {}
    virtual ~Command() {}
    Q_INVOKABLE virtual void execute() = 0;
};

class Light : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString status READ status WRITE setStatus NOTIFY statusChanged)
public:
    explicit Light(QObject* parent = nullptr) : QObject(parent), m_status("Light is OFF -") {}

    QString status() const { return m_status; }
    void setStatus(const QString& s) {
        if (m_status != s) {
            m_status = s;
            emit statusChanged();
        }
    }

    Q_INVOKABLE void turnOn() { setStatus("Light is ON 💡"); }
    Q_INVOKABLE void turnOff() { setStatus("Light is OFF -"); }

signals:
    void statusChanged();

private:
    QString m_status;
};

class TurnOnCommand : public Command {
    Q_OBJECT
public:
    TurnOnCommand(Light* light, QObject* parent = nullptr) : Command(parent), m_light(light) {}
    void execute() override { if (m_light) m_light->turnOn(); }
private:
    Light* m_light;
};

class TurnOffCommand : public Command {
    Q_OBJECT
public:
    TurnOffCommand(Light* light, QObject* parent = nullptr) : Command(parent), m_light(light) {}
    void execute() override { if (m_light) m_light->turnOff(); }
private:
    Light* m_light;
};

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Light light;

    TurnOnCommand turnOnCmd(&light);
    TurnOffCommand turnOffCmd(&light);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("light", &light);
    engine.rootContext()->setContextProperty("turnOnCmd", &turnOnCmd);
    engine.rootContext()->setContextProperty("turnOffCmd", &turnOffCmd);

    engine.load(QUrl::fromLocalFile("/home/hossein/qtProjects/command_pattern_qtquick/Main.qml"));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}

#include "main.moc"
