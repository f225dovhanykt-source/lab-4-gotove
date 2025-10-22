#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

class DataCarrier {
protected:
    double capacity;
public:
    DataCarrier(double c = 0.0) : capacity(c) {}
    virtual ~DataCarrier() {}
    virtual void print(ostream& os) const {
        os << "Обсяг: " << capacity << " ГБ" << endl;
    }
    friend ostream& operator<<(ostream& os, const DataCarrier& dc) {
        dc.print(os);
        return os;
    }
    friend istream& operator>>(istream& is, DataCarrier& dc) {
        is >> dc.capacity;
        return is;
    }
};

class HardDrive : public DataCarrier {
protected:
    int cylinders;
    int tracks;
    int sectors;
    string brand;
public:
    HardDrive(double c = 0, int cyl = 0, int tr = 0, int sec = 0, string br = "")
        : DataCarrier(c), cylinders(cyl), tracks(tr), sectors(sec), brand(br) {
    }
    ~HardDrive() {}
    void print(ostream& os) const override {
        os << "Вінчестер:\n";
        os << "Марка: " << brand << endl;
        os << "Обсяг: " << capacity << " ГБ" << endl;
        os << "Циліндри: " << cylinders << ", Доріжки: " << tracks << ", Сектори: " << sectors << endl;
    }
    friend ostream& operator<<(ostream& os, const HardDrive& hd) {
        hd.print(os);
        return os;
    }
    friend istream& operator>>(istream& is, HardDrive& hd) {
        is >> hd.capacity >> hd.cylinders >> hd.tracks >> hd.sectors >> hd.brand;
        return is;
    }
};

class OpticalDisk : public DataCarrier {
protected:
    int cylinders;
    int tracks;
    int sectors;
    string brand;
public:
    OpticalDisk(double c = 0, int cyl = 0, int tr = 0, int sec = 0, string br = "")
        : DataCarrier(c), cylinders(cyl), tracks(tr), sectors(sec), brand(br) {
    }
    ~OpticalDisk() {}
    void print(ostream& os) const override {
        os << "Оптичний диск:\n";
        os << "Марка: " << brand << endl;
        os << "Обсяг: " << capacity << " ГБ" << endl;
        os << "Циліндри: " << cylinders << ", Доріжки: " << tracks << ", Сектори: " << sectors << endl;
    }
    friend ostream& operator<<(ostream& os, const OpticalDisk& od) {
        od.print(os);
        return os;
    }
    friend istream& operator>>(istream& is, OpticalDisk& od) {
        is >> od.capacity >> od.cylinders >> od.tracks >> od.sectors >> od.brand;
        return is;
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "ukr");

    HardDrive hdd(512, 800, 1600, 3200, "Seagate");
    OpticalDisk dvd(4.7, 100, 200, 400, "Verbatim");

    ofstream fout("output.txt");
    if (fout.is_open()) {
        fout << hdd << endl;
        fout << dvd << endl;
        fout.close();
        cout << "Інформацію записано у файл output.txt\n";
    }
    else {
        cout << "Помилка відкриття файлу!\n";
    }

    ifstream fin("output.txt");
    string line;
    cout << "\nВміст файлу:\n\n";
    while (getline(fin, line)) cout << line << endl;
    fin.close();

    system("pause");
    return 0;
}
