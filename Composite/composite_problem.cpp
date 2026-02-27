#include <iostream>
#include <vector>
#include <string>

class File
{
public:
    File(std::string n, int s) : name(n), size(s) {}
    int getSize() { return size; }

    void printName(int indent = 0)
    {
        std::cout << std::string(indent, ' ') << name << std::endl;
    }

private:
    std::string name;
    int size;
};

class Directory
{
public:
    Directory(std::string n) : name(n) {}

    void addFile(File *f) { files.push_back(f); }
    void addDirectory(Directory *d) { directories.push_back(d); }

    int getSize()
    {
        int total = 0;
        for (auto f : files)
            total += f->getSize();
        for (auto d : directories)
            total += d->getSize();
        return total;
    }

    void printName(int indent = 0)
    {
        std::cout << std::string(indent, ' ') << name << "/" << std::endl;
        for (auto f : files)
            f->printName(indent + 2);
        for (auto d : directories)
            d->printName(indent + 2);
    }

private:
    std::string name;
    std::vector<File *> files;
    std::vector<Directory *> directories;
};

int main()
{
    File *file1 = new File("a.txt", 100);
    File *file2 = new File("b.txt", 200);

    Directory *root = new Directory("root");
    Directory *subDir = new Directory("docs");

    File *file3 = new File("c.txt", 300);
    subDir->addFile(file3);

    root->addFile(file1);
    root->addFile(file2);
    root->addDirectory(subDir);

    std::cout << "Total size: " << root->getSize() << " bytes" << std::endl;
    root->printName();

    // cleanup
    delete file1;
    delete file2;
    delete file3;
    delete subDir;
    delete root;

    return 0;
}
