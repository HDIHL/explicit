#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Reservoir {
private:
    char* name;
    double width;
    double length;
    double maxDepth;
    string type;

    //функция копирования строки
    char* copyString(const char* str) {
        if (!str) return nullptr;
        int len = strlen(str) + 1;
        char* newStr = new char[len];
        for (int i = 0; i < len; i++)
            newStr[i] = str[i];
        return newStr;
    }

public:
    //конструктор по умолчанию
    explicit Reservoir()
        : name(nullptr), width(0), length(0), maxDepth(0), type("unknown") {
    }

    //конструктор с параметрами
    explicit Reservoir(const char* _name, double w, double l, double d, const string& _type)
        : width(w), length(l), maxDepth(d), type(_type)
    {
        name = copyString(_name);
    }

    //конструктор копирования
    Reservoir(const Reservoir& other)
        : width(other.width), length(other.length), maxDepth(other.maxDepth), type(other.type)
    {
        name = copyString(other.name);
    }

    //оператор присваивания
    Reservoir& operator=(const Reservoir& other) {
        if (this != &other) {
            delete[] name;
            name = copyString(other.name);
            width = other.width;
            length = other.length;
            maxDepth = other.maxDepth;
            type = other.type;
        }
        return *this;
    }

    //деструктор
    ~Reservoir() {
        delete[] name;
    }

    //сеттеры
    void setName(const char* n) { delete[] name; name = copyString(n); }
    void setWidth(double w) { width = w; }
    void setLength(double l) { length = l; }
    void setMaxDepth(double d) { maxDepth = d; }
    void setType(const string& t) { type = t; }

    //геттеры
    const char* getName() const { return name; }
    double getWidth() const { return width; }
    double getLength() const { return length; }
    double getMaxDepth() const { return maxDepth; }
    string getType() const { return type; }

    //вычисления
    double volume() const { return width * length * maxDepth; }
    double surfaceArea() const { return width * length; }

    bool sameType(const Reservoir& other) const { return type == other.type; }
    bool largerSurfaceThan(const Reservoir& other) const {
        if (!sameType(other)) return false;
        return surfaceArea() > other.surfaceArea();
    }

    void print() const {
        cout << "Name: " << (name ? name : "Unknown") << "\n";
        cout << "Type: " << type << "\n";
        cout << "Width: " << width << ", Length: " << length << ", Max Depth: " << maxDepth << "\n";
        cout << "Surface Area: " << surfaceArea() << ", Volume: " << volume() << "\n";
    }

    void saveText(ofstream& out) const {
        out << (name ? name : "Unknown") << " " << type << " "
            << width << " " << length << " " << maxDepth << "\n";
    }

    void saveBinary(ofstream& out) const {
        int nameLen = name ? strlen(name) : 0;
        out.write((char*)&nameLen, sizeof(nameLen));
        if (nameLen > 0) out.write(name, nameLen);

        int typeLen = type.length();
        out.write((char*)&typeLen, sizeof(typeLen));
        out.write(type.c_str(), typeLen);

        out.write((char*)&width, sizeof(width));
        out.write((char*)&length, sizeof(length));
        out.write((char*)&maxDepth, sizeof(maxDepth));
    }
};

class ReservoirArray {
private:
    Reservoir* arr;
    int size;
    int capacity;

    void resize(int newCapacity) {
        Reservoir* newArr = new Reservoir[newCapacity];
        for (int i = 0; i < size; i++)
            newArr[i] = arr[i];        //конструктор копирования
        delete[] arr;
        arr = newArr;
        capacity = newCapacity;
    }

public:
    ReservoirArray() : arr(nullptr), size(0), capacity(0) {}
    ~ReservoirArray() { delete[] arr; }

    void add(const Reservoir& r) {
        if (size == capacity) {
            int newCap = (capacity == 0) ? 2 : capacity * 2;
            resize(newCap);
        }
        arr[size++] = r;
    }

    void removeLast() {
        if (size > 0) size--;
    }

    void printAll() const {
        for (int i = 0; i < size; i++) {
            cout << "Reservoir #" << i + 1 << ":\n";
            arr[i].print();
            cout << "\n";
        }
    }

    void saveText(const string& filename) const {
        ofstream out(filename);
        for (int i = 0; i < size; i++)
            arr[i].saveText(out);
        out.close();
    }

    void saveBinary(const string& filename) const {
        ofstream out(filename, ios::binary);
        for (int i = 0; i < size; i++)
            arr[i].saveBinary(out);
        out.close();
    }
};


int main() {
    Reservoir r1("Lake Blue", 100, 200, 50, "lake");
    Reservoir r2("Sea Green", 500, 1000, 300, "sea");
    Reservoir r3("Pool Small", 10, 20, 2, "pool");

    ReservoirArray arr;
    arr.add(r1);
    arr.add(r2);
    arr.add(r3);

    cout << "  All Reservoirs  \n";
    arr.printAll();

    arr.saveText("reservoirs.txt");
    arr.saveBinary("reservoirs.bin");

    Reservoir r4;
    r4 = r1;
    cout << "  Copied Reservoir (r4 = r1)  \n";
    r4.print();

    return 0;
}

