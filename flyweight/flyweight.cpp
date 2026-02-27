#include <iostream>
#include <unordered_map>
#include <memory>
#include <vector>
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

class CharacterStyle {
public:
    std::string font;
    int size;
    bool bold;

    CharacterStyle(std::string font, int size, bool bold)
        : font(font), size(size), bold(bold) {}
};

class CharacterStyleFactory {
private:
    std::unordered_map<std::string, std::shared_ptr<CharacterStyle>> styles;
public:
    std::shared_ptr<CharacterStyle> getStyle(const std::string& font, int size, bool bold) {
        std::string key = font + "_" + std::to_string(size) + "_" + (bold ? "B" : "N");
        if (styles.find(key) == styles.end()) {
            styles[key] = std::make_shared<CharacterStyle>(font, size, bold);
        }
        return styles[key];
    }

    size_t getStyleCount() const { return styles.size(); }
};

class Character {
private:
    char symbol;
    int x, y;
    std::shared_ptr<CharacterStyle> style;
public:
    Character(char symbol, int x, int y, std::shared_ptr<CharacterStyle> style)
        : symbol(symbol), x(x), y(y), style(style) {}
    
    void draw() const {
        std::cout << "Draw '" << symbol << "' at (" << x << "," << y
                  << ") with " << style->font << " size " << style->size
                  << (style->bold ? " bold" : "") << "\n";
    }
};

int main() {
    CharacterStyleFactory factory;
    std::vector<Character> text;
    
    Timer timer;

    auto style = factory.getStyle("Arial", 12, false);

    timer.reset();

    for (int i = 0; i < 50000000; ++i) {
        text.emplace_back('a', i % 100, i / 100, style);
    }
    
    
    std::cout << "After creation:\n";
    std::cout << "  Time: " << timer.elapsedMs() << " ms\n";

    std::cout << "Created " << text.size() << " characters with only "
              << factory.getStyleCount() << " style objects.\n";
    std::cout << "Now check RAM usage in another terminal (e.g., using 'top' or 'htop').\n";
    std::cout << "Press Enter to continue cleanup...";
    std::cin.get();  // <--- pause here

    for (const auto& c : text) {
        c.draw();
    }

    return 0;
}
