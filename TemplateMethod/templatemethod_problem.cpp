#include <iostream>
#include <string>

class CSVParser {
public:
    void processData() {
        readData();
        parseCSV();
        saveToDatabase();
    }

private:
    void readData() { std::cout << "Reading CSV data from file\n"; }
    void parseCSV() { std::cout << "Parsing CSV format\n"; }
    void saveToDatabase() { std::cout << "Saving parsed CSV data to database\n"; }
};

class JSONParser {
public:
    void processData() {
        readData();
        parseJSON();
        saveToDatabase();
    }

private:
    void readData() { std::cout << "Reading JSON data from file\n"; }
    void parseJSON() { std::cout << "Parsing JSON format\n"; }
    void saveToDatabase() { std::cout << "Saving parsed JSON data to database\n"; }
};

int main() {
    CSVParser csv;
    JSONParser json;

    csv.processData();
    json.processData();
}
