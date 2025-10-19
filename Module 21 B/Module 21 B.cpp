#include <iostream>
#include <fstream>
#include <iomanip>
#include <bitset>

class FileHandler {
public:
    virtual ~FileHandler() = default;

    virtual void Display(const char* path) = 0;
};

class TextFileHandler : public FileHandler {
public:
    void Display(const char* path) override {
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Не вдалося відкрити файл: " << path << std::endl;
            return;
        }

        std::cout << "Вміст файлу (текст):\n";
        char ch;
        while (file.get(ch)) {
            std::cout << ch;
        }
        std::cout << std::endl;
        file.close();
    }
};

class AsciiFileHandler : public FileHandler {
public:
    void Display(const char* path) override {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Не вдалося відкрити файл: " << path << std::endl;
            return;
        }

        std::cout << "Вміст файлу (ASCII-коди):\n";
        unsigned char ch;
        while (file.read(reinterpret_cast<char*>(&ch), sizeof(ch))) {
            std::cout << static_cast<int>(ch) << " ";
        }
        std::cout << std::endl;
        file.close();
    }
};

class BinaryFileHandler : public FileHandler {
public:
    void Display(const char* path) override {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Не вдалося відкрити файл: " << path << std::endl;
            return;
        }

        std::cout << "Вміст файлу (двійковий вигляд):\n";
        unsigned char ch;
        while (file.read(reinterpret_cast<char*>(&ch), sizeof(ch))) {
            std::cout << std::bitset<8>(ch) << " ";
        }
        std::cout << std::endl;
        file.close();
    }
};

int main() {
    const char* filename = "test.txt";

    FileHandler* handlers[] = {
        new TextFileHandler(),  
        new AsciiFileHandler(),
        new BinaryFileHandler()
    };

    for (auto handler : handlers) {
        handler->Display(filename);
        std::cout << "-----------------------------\n";
    }

    for (auto handler : handlers) {
        delete handler;
    }

    return 0;
}

