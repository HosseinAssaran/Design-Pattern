#include <iostream>
#include <string>

class Button {
public:
	virtual void render() = 0;
};

class Checkbox {
public:
	virtual void render() = 0;
};

class WindowsButton : public Button {
public:
    void render() { std::cout << "Render Windows Button\n"; }
};


class WindowsCheckbox : public Checkbox {
public:
    void render() { std::cout << "Render Windows Checkbox\n"; }
};

class MacButton : public Button {
public:
    void render() { std::cout << "Render Mac Button\n"; }
};

class MacCheckbox : public Checkbox {
public:
    void render() { std::cout << "Render Mac Checkbox\n"; }
};

class AbstractFactory {
public:
	virtual Button*  createButton() = 0;
	virtual Checkbox* createCheckbox() = 0;
};

class WinFactory : public AbstractFactory {
public:
	Button* createButton() override {
		return new WindowsButton();
	}
	Checkbox* createCheckbox() override {
		return new WindowsCheckbox();
	}
};

class MacFactory : public AbstractFactory {
    Button* createButton() override {
        return new MacButton();
    }
    Checkbox* createCheckbox() override {
        return new MacCheckbox();
    }
};

// Client code
void buildUI(AbstractFactory* factory) {
    Button* btn = factory->createButton();
    Checkbox* chk = factory->createCheckbox();

    btn->render();
    chk->render();

    delete btn;
    delete chk;
}

int main() {
    std::string platform;
    std::cout << "Enter platform (windows/mac): ";
    std::cin >> platform;

    if (platform == "windows") {
        WinFactory* f =  new WinFactory;
		buildUI(f); 
    } else if (platform == "mac") {
    	MacFactory* f = new MacFactory;
		buildUI(f);
	} else {
        std::cout << "Unknown platform!\n";
    }

    return 0;
}

