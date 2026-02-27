#include <iostream>
#include <vector>
#include <string>

class File;
class Directory;

class FSVisitor
{
public:
    virtual void visit(File &f) = 0;
    virtual void visit(Directory &d) = 0;
    virtual ~FSVisitor() = default;
};

class FileSystemElement {
public:
    virtual void accept(class FSVisitor& v) = 0;
    virtual ~FileSystemElement() = default;
};

class File : public FileSystemElement {
public:
    std::string name;
    size_t size;

    File(std::string n, size_t s) : name(n), size(s) {}

    void accept(FSVisitor& v) override {
        v.visit(*this);
    }
};

class Directory : public FileSystemElement
{
public:
    std::string name;
    std::vector<FileSystemElement *> children;

    Directory(std::string n) : name(n) {}

    void add(FileSystemElement *e)
    {
        children.push_back(e);
    }

    void accept(FSVisitor &v) override
    {
        v.visit(*this);
    }
};


class SizeVisitor : public FSVisitor
{
public:
    size_t totalSize = 0;

    void visit(File &f) override
    {
        totalSize += f.size;
    }

    void visit(Directory &d) override
    {
        for (auto *child : d.children)
        {
            child->accept(*this);
        }
    }
};

class PrintVisitor : public FSVisitor
{
public:
    int depth = 0;

    void visit(File &f) override
    {
        std::cout << std::string(depth * 2, ' ')
                  << "- " << f.name << "\n";
    }

    void visit(Directory &d) override
    {
        std::cout << std::string(depth * 2, ' ')
                  << "+ " << d.name << "/\n";
        depth++;
        for (auto *child : d.children)
        {
            child->accept(*this);
        }
        depth--;
    }
};

int main()
{
    Directory *root = new Directory("root");
    Directory *home = new Directory("home");
    Directory *user = new Directory("user");
    File *file1 = new File("file1.txt", 100);
    File *file2 = new File("file2.txt", 200);
    File *file3 = new File("file3.txt", 300);

    user->add(file1);
    user->add(file2);
    home->add(user);
    root->add(home);
    root->add(file3);

    PrintVisitor printVisitor;
    root->accept(printVisitor);

    SizeVisitor sizeVisitor;
    root->accept(sizeVisitor);
    std::cout << "Total size: " << sizeVisitor.totalSize << " bytes\n";

    // Clean up
    delete file1;
    delete file2;
    delete file3;
    delete user;
    delete home;
    delete root;

    return 0;
}
