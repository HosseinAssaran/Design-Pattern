#include <iostream>
#include <vector>
#include <string>

// Common interface for both File and Directory
class FileSystemNode
{
public:
    virtual int getSize() = 0;
    virtual void printName(int indent = 0) = 0;
    virtual ~FileSystemNode() {}
};

// Leaf node: File
class File : public FileSystemNode
{
public:
    File(std::string n, int s) : name(n), size(s) {}

    int getSize() override
    {
        return size;
    }

    void printName(int indent = 0) override
    {
        std::cout << std::string(indent, ' ') << name << std::endl;
    }

private:
    std::string name;
    int size;
};

// Composite node: Directory
class Directory : public FileSystemNode
{
public:
    Directory(std::string n) : name(n) {}

    void add(FileSystemNode *node)
    {
        children.push_back(node);
    }

    int getSize() override
    {
        int total = 0;
        for (auto c : children)
            total += c->getSize();
        return total;
    }

    void printName(int indent = 0) override
    {
        std::cout << std::string(indent, ' ') << name << "/" << std::endl;
        for (auto c : children)
            c->printName(indent + 2);
    }

    ~Directory()
    {
        for (auto c : children)
            delete c;
    }

private:
    std::string name;
    std::vector<FileSystemNode *> children;
};

// ==================== MAIN ====================
int main()
{
    Directory *root = new Directory("root");
    File *file1 = new File("a.txt", 100);
    File *file2 = new File("b.txt", 200);

    Directory *subDir = new Directory("docs");
    File *file3 = new File("c.txt", 300);

    subDir->add(file3);
    root->add(file1);
    root->add(file2);
    root->add(subDir);

    std::cout << "Total size: " << root->getSize() << " bytes" << std::endl;
    root->printName();

    delete root; // recursive cleanup inside Directory destructor
    return 0;
}
