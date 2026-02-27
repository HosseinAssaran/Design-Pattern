#include <stack>
#include <string>
#include <iostream>

class Memento
{
private:
    std::string state;
    int count;

public:
    Memento(const std::string &s, const int c) : state(s), count(c) {}

    std::string getText() const
    {
        return state;
    }
    int getCount() const 
    {
        return count;
    }
};

class TextEditor
{
private:
    std::string text;
    int count;

    void increase_count()
    {
        count++;
    }

public:
    void type(const std::string &newText)
    {
        text += newText;
        increase_count();
    }

    Memento save() const
    {
        return Memento(text, count);
    }

    void restore(const Memento &memento)
    {
        text = memento.getText();
        count = memento.getCount();
    }

    void show() const
    {
        std::cout << "Text: " << text << " --- Word Count: "  << count << std::endl;
    }
};

class History
{
private:
    std::stack<Memento> history;

public:
    void push(const Memento &m)
    {
        history.push(m);
    }

    Memento pop()
    {
        Memento m = history.top();
        history.pop();

        return m;
    }
};

int main()
{
    TextEditor editor;
    History history;

    history.push(editor.save());
    editor.type("Hello ");

    history.push(editor.save());
    editor.type("World");

    editor.show();

    editor.restore(history.pop());

    editor.show();
}