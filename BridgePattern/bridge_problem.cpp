#include <iostream>
using namespace std;

// Each Shape + Renderer combination needs its own class 😱
class OpenGLCircle {
public:
    void draw() {
        cout << "OpenGL: Drawing Circle\n";
    }
};

class DirectXCircle {
public:
    void draw() {
        cout << "DirectX: Drawing Circle\n";
    }
};

class OpenGLRectangle {
public:
    void draw() {
        cout << "OpenGL: Drawing Rectangle\n";
    }
};

class DirectXRectangle {
public:
    void draw() {
        cout << "DirectX: Drawing Rectangle\n";
    }
};

// Client
int main()
{
    cout << "Choose renderer (1 = OpenGL, 2 = DirectX): ";
    int choice;
    cin >> choice;

    if (choice == 1)
    {
        OpenGLCircle circle1;
        circle1.draw();

        OpenGLRectangle rect1;
        rect1.draw();
    }
    else
    {
        DirectXCircle circle2;
        circle2.draw();

        DirectXRectangle rect2;
        rect2.draw();
    }

    return 0;
}
