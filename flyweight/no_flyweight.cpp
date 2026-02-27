#include <iostream>
#include <vector>
#include <string>
#include <chrono>

// 🕒 Measure elapsed time
class Timer {
    std::chrono::high_resolution_clock::time_point start;
public:
    Timer() { reset(); }
    void reset() { start = std::chrono::high_resolution_clock::now(); }
    double elapsedMs() const {
        return std::chrono::duration<double, std::milli>(
            std::chrono::high_resolution_clock::now() - start).count();
    }
};

class Character {
public:
    char symbol;
    std::string font;
    int size;
    bool bold;
    int x, y;

    Character(char symbol, std::string font, int size, bool bold, int x, int y)
        : symbol(symbol), font(font), size(size), bold(bold), x(x), y(y) {}

    void draw() const {
        std::cout << "Draw '" << symbol << "' at (" << x << "," << y
                  << ") with " << font << " size " << size
                  << (bold ? " bold" : "") << "\n";
    }
};

int main() {
    std::vector<Character*> text;
    
    Timer timer;
    timer.reset();

    // Create 50 million characters with same font and size!
    for (int i = 0; i < 50000000; ++i) {
        text.push_back(new Character('a', "Arial", 12, false, i % 100, i / 100));
    }
    
    std::cout << "After creation:\n";
    std::cout << "  Time: " << timer.elapsedMs() << " ms\n";

    std::cout << "Created " << text.size() << " characters.\n";
    std::cout << "Now check RAM usage in another terminal (e.g., using 'top' or 'htop').\n";
    std::cout << "Press Enter to continue cleanup...";
    std::cin.get();  // <--- pause here

    for (Character* c : text) {
        c->draw();
    }

    // Cleanup
    for (auto c : text) delete c;

    return 0;
}
