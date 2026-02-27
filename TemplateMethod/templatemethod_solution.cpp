#include <iostream>
#include <string>

class DataParser
{
public:
    // Template Method – defines the skeleton of the algorithm
    void processData()
    {
        readData();
        parseData(); // This step will vary per subclass
        saveToDatabase();
    }

protected:
    void readData()
    {
        std::cout << "Reading data from file\n";
    }

    void saveToDatabase()
    {
        std::cout << "Saving parsed data to database\n";
    }

    // Abstract method (hook)
    virtual void parseData() = 0;
};

class CSVParser : public DataParser
{
protected:
    void parseData() override
    {
        std::cout << "Parsing CSV format\n";
    }
};

class JSONParser : public DataParser
{
protected:
    void parseData() override
    {
        std::cout << "Parsing JSON format\n";
    }
};

int main()
{
    CSVParser csv;
    JSONParser json;

    csv.processData();
    json.processData();
}
