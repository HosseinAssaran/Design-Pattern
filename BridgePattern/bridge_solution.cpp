#include <iostream>
using namespace std;

// Renderer interface
class Renderer
{
public:
    virtual void renderCircle() = 0;
    virtual void renderRectangle() = 0;
    virtual ~Renderer() {}
};

// Two implementations
class OpenGLRenderer : public Renderer
{
public:
    void renderCircle() override { cout << "OpenGL: Drawing Circle\n"; }
    void renderRectangle() override { cout << "OpenGL: Drawing Rectangle\n"; }
};
class DirectXRenderer : public Renderer
{
public:
    void renderCircle() override { cout << "DirectX: Drawing Circle\n"; }
    void renderRectangle() override { cout << "DirectX: Drawing Rectangle\n"; }
};

// Shape abstraction
class Shape
{
protected:
    Renderer *renderer;

public:
    Shape(Renderer *r) : renderer(r) {}
    virtual void draw() = 0;
};

// Refined abstractions
class Circle : public Shape
{
public:
    Circle(Renderer *r) : Shape(r) {}
    void draw() override { renderer->renderCircle(); }
};

class Rectangle : public Shape
{
public:
    Rectangle(Renderer *r) : Shape(r) {}
    void draw() override { renderer->renderRectangle(); }
};

// Client
int main()
{
    cout << "Choose renderer (1 = OpenGL, 2 = DirectX): ";
    int choice;
    cin >> choice;

    Renderer *renderer;
    if (choice == 1)
        renderer = new OpenGLRenderer();
    else
        renderer = new DirectXRenderer();

    Circle c(renderer);
    Rectangle r(renderer);

    c.draw(); // Uses renderer selected by user
    r.draw();

    return 0;
}