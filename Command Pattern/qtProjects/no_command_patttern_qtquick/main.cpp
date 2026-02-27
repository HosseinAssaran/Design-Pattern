#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>
#include <QString>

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



int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Light light;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("light", &light);
    engine.load(QUrl(QStringLiteral("/home/hossein/qtProjects/no_command_patttern_qtquick/Main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}

#include "main.moc"
