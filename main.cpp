#include <iostream>
#include <algorithm>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>
#include <ctime>

using namespace std;

class DynamicArray {
protected:
    int* data;
    int size;

public:
    DynamicArray(int arrSize) {
        size = arrSize;
        data = new int[size]();
    }

    DynamicArray(const DynamicArray& other) : size(other.size), data(new int[other.size]) {
        copy(other.data, other.data + other.size, data);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            copy(other.data, other.data + other.size, data);
        }
        return *this;
    }

    virtual ~DynamicArray() {
        delete[] data;
    }

    void setValue(int index, int value) {
        if (index >= 0 && index < size) {
            if (value >= -100 && value <= 100) {
                data[index] = value;
            } else {
                cout << "Error: Value " << value << " out of range [-100, 100]" << endl;
            }
        } else {
            cout << "Error: Index " << index << " out of bounds" << endl;
        }
    }

    int getValue(int index) const {
        if (index >= 0 && index < size) {
            return data[index];
        } else {
            cout << "Error: Index " << index << " out of bounds" << endl;
            return 0;
        }
    }

    void print() const {
        cout << "Array [size: " << size << "]: ";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << endl;
    }

    void addValue(int value) {
        if (value >= -100 && value <= 100) {
            int* newData = new int[size + 1];
            copy(data, data + size, newData);
            newData[size] = value;
            delete[] data;
            data = newData;
            size++;
        } else {
            cout << "Error: Value " << value << " out of range [-100, 100]" << endl;
        }
    }

    DynamicArray add(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 + val2;
        }
        return result;
    }

    DynamicArray subtract(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 - val2;
        }
        
        return result;
    }

    int getSize() const {
        return size;
    }

    virtual void saveToFile() const {
        cout << "Base class save method (should be overridden)" << endl;
    }

protected:
    string getCurrentDateTimeString() const {
        auto now = chrono::system_clock::now();
        auto now_time_t = chrono::system_clock::to_time_t(now);
        auto now_tm = *localtime(&now_time_t);
        
        ostringstream oss;
        oss << put_time(&now_tm, "%Y-%m-%d_%H-%M-%S");
        return oss.str();
    }
};

class ArrTxt : public DynamicArray {
public:
    ArrTxt(int arrSize) : DynamicArray(arrSize) {}
    
    ArrTxt(const DynamicArray& other) : DynamicArray(other) {}
    
    void saveToFile() const override {
        string filename = getCurrentDateTimeString() + ".txt";
        ofstream file(filename);
        
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << " for writing." << endl;
            return;
        }
        
        file << "Dynamic Array [size: " << size << "]\n";
        file << "Elements:\n";
        for (int i = 0; i < size; i++) {
            file << "Index " << i << ": " << data[i];
            if (i < size - 1) file << "\n";
        }
        
        file.close();
        cout << "Array saved to " << filename << " (TXT format)" << endl;
    }
    
    static ArrTxt loadFromTxt(const string& filename) {
        ifstream file(filename);
        ArrTxt arr(0);
        
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << " for reading." << endl;
            return arr;
        }
        
        string line;
        int count = 0;
        
        getline(file, line);
        getline(file, line);
        
        while (getline(file, line)) {
            count++;
        }
        
        file.clear();
        file.seekg(0);
        
        getline(file, line);
        getline(file, line);
        
        arr.size = count;
        arr.data = new int[count];
        
        for (int i = 0; i < count; i++) {
            getline(file, line);
            size_t colonPos = line.find_last_of(":");
            if (colonPos != string::npos) {
                string valueStr = line.substr(colonPos + 2);
                arr.data[i] = stoi(valueStr);
            }
        }
        
        file.close();
        cout << "Array loaded from " << filename << endl;
        return arr;
    }
};

class ArrCSV : public DynamicArray {
public:
    ArrCSV(int arrSize) : DynamicArray(arrSize) {}
    
    ArrCSV(const DynamicArray& other) : DynamicArray(other) {}
    
    void saveToFile() const override {
        string filename = getCurrentDateTimeString() + ".csv";
        ofstream file(filename);
        
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << " for writing." << endl;
            return;
        }
        
        file << "Index,Value\n";
        
        for (int i = 0; i < size; i++) {
            file << i << "," << data[i];
            if (i < size - 1) file << "\n";
        }
        
        file.close();
        cout << "Array saved to " << filename << " (CSV format)" << endl;
    }
    
    static ArrCSV loadFromCsv(const string& filename) {
        ifstream file(filename);
        ArrCSV arr(0);
        
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << " for reading." << endl;
            return arr;
        }
        
        string line;
        int count = 0;
        
        getline(file, line);
        
        while (getline(file, line)) {
            count++;
        }
        
        file.clear();
        file.seekg(0);
        
        getline(file, line);
        
        arr.size = count;
        arr.data = new int[count];
        
        for (int i = 0; i < count; i++) {
            getline(file, line);
            size_t commaPos = line.find(",");
            if (commaPos != string::npos) {
                string valueStr = line.substr(commaPos + 1);
                arr.data[i] = stoi(valueStr);
            }
        }
        
        file.close();
        cout << "Array loaded from " << filename << endl;
        return arr;
    }
};

int main() {
    cout << "=== Testing Dynamic Array Classes ===\n" << endl;
    
    DynamicArray arr1(4);
    arr1.setValue(0, 10);
    arr1.setValue(1, -50);
    arr1.setValue(2, 100);
    arr1.setValue(3, 25);
    
    cout << "Original array:" << endl;
    arr1.print();
    cout << endl;
    
    cout << "=== Testing ArrTxt class ===" << endl;
    ArrTxt txtArray(arr1);
    txtArray.saveToFile();
    cout << endl;
    
    cout << "=== Testing ArrCSV class ===" << endl;
    ArrCSV csvArray(arr1);
    csvArray.saveToFile();
    cout << endl;
    
    cout << "=== Polymorphism demonstration ===" << endl;
    DynamicArray* arrays[2];
    
    arrays[0] = new ArrTxt(3);
    arrays[0]->setValue(0, 1);
    arrays[0]->setValue(1, 2);
    arrays[0]->setValue(2, 3);
    
    arrays[1] = new ArrCSV(3);
    arrays[1]->setValue(0, 4);
    arrays[1]->setValue(1, 5);
    arrays[1]->setValue(2, 6);
    
    for (int i = 0; i < 2; i++) {
        arrays[i]->print();
        arrays[i]->saveToFile();
        cout << endl;
    }
    
    for (int i = 0; i < 2; i++) {
        delete arrays[i];
    }
    
    cout << "Testing array operations" << endl;
    ArrTxt arr2(2);
    arr2.setValue(0, 30);
    arr2.setValue(1, -20);
    
    ArrCSV arr3(2);
    arr3.setValue(0, 10);
    arr3.setValue(1, 20);
    
    DynamicArray sumResult = arr2.add(arr3);
    cout << "Sum result: ";
    sumResult.print();
    
    ArrTxt sumResultTxt(sumResult);
    sumResultTxt.saveToFile();
    
    return 0;
}