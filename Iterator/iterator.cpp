#include <iostream>

class Iterator {
public:
    virtual ~Iterator() = default;
    virtual bool hasNext() const = 0;
    virtual int next() = 0;
};

class Aggregate
{
public:
    virtual ~Aggregate() = default;
    virtual Iterator *createIterator() = 0;
};

class SensorData : public Aggregate
{
public:
    SensorData() : size(0) {}

    void add(int value)
    {
        if (size < MAX)
        {
            data[size++] = value;
        }
    }

    int get(int index) const
    {
        return data[index];
    }

    int count() const
    {
        return size;
    }

    Iterator *createIterator() override;

private:
    static constexpr int MAX = 10;
    int data[MAX];
    int size;
};

class SensorIterator : public Iterator
{
public:
    explicit SensorIterator(const SensorData &sensorData)
        : collection(sensorData), index(0) {}

    bool hasNext() const override
    {
        return index < collection.count();
    }

    int next() override
    {
        return collection.get(index++);
    }

private:
    const SensorData &collection;
    int index;
};

Iterator *SensorData::createIterator()
{
    return new SensorIterator(*this);
}

int main()
{
    SensorData sensorData;
    sensorData.add(10);
    sensorData.add(20);
    sensorData.add(30);

    Iterator *it = sensorData.createIterator();
    
    while (it->hasNext())
    {
        std::cout << it->next() << std::endl;
    }

    delete it;
    return 0;
}   