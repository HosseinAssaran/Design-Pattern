#include <iostream>
#include <vector>
#include <string>

class TextEditor
{
private:
    std::string text;
    std::vector<std::string> history;

public:
    void type(const std::string &newText)
    {
        history.push_back(text); // save current state
        text += newText;
    }

    void undo()
    {
        if (!history.empty())
        {
            text = history.back();
            history.pop_back();
        }
    }

    void show() const
    {
        std::cout << "Text: " << text << std::endl;
    }
};

int main()
{
    TextEditor editor;

    editor.type("Hello ");
    editor.type("World");
    editor.show();

    editor.undo();
    editor.show();
}