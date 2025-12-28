#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Employee {
private:
    int id;         
    string name;      
    float salary;   

public:
    Employee() : id(0), name(""), salary(0) {}

    Employee(int id, string name, float salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
    }

    void input(int id) {
        this->id = id;
        cout << "Nhap ten nhan vien: ";
        getline(cin, name);

        cout << "Nhap luong nhan vien: ";
        while (!(cin >> salary)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Nhap sai! Vui long nhap lai luong: ";
        }
        cin.ignore();
    }

    void printInfo() const {
        cout << "ID: " << id << " - Ten: " << name << " - Luong: " << salary << endl;
    }

    int getId() const { return id; }

    string getName() const { return name; }

    float getSalary() const { return salary; }

    void setSalary(float salary) { this->salary = salary; }
};


class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;

public:
    EmployeeManager() : nextId(3001) {}

    void addEmployee() {
        Employee emp;
        emp.input(nextId);
        list.push_back(emp);
        cout << "Them nhan vien thanh cong voi ID: " << nextId << endl;
        nextId++;
    }

    void showAll() const {
        if (list.empty()) {
            cout << "Danh sach nhan vien rong!" << endl;
            return;
        }
        cout << "----- DANH SACH NHAN VIEN -----" << endl;
        for (const auto &emp : list) {
            emp.printInfo();
        }
    }

    void updateSalaryById() {
        int id;
        cout << "Nhap ID nhan vien can cap nhat luong: ";
        cin >> id;
        cin.ignore();

        bool found = false;
        for (auto &emp : list) {
            if (emp.getId() == id) {
                float newSalary;
                cout << "Nhap luong moi: ";
                while (!(cin >> newSalary)) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Nhap sai! Vui long nhap lai luong: ";
                }
                cin.ignore();
                emp.setSalary(newSalary);
                cout << "Cap nhat luong thanh cong!" << endl;
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Khong tim thay nhan vien voi ID: " << id << endl;
        }
    }

    void deleteById() {
        int id;
        cout << "Nhap ID nhan vien can xoa: ";
        cin >> id;
        cin.ignore();

        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->getId() == id) {
                list.erase(it);
                cout << "Xoa nhan vien thanh cong!" << endl;
                return;
            }
        }
        cout << "Khong tim thay nhan vien voi ID: " << id << endl;
    }

    void findById() const {
        int id;
        cout << "Nhap ID nhan vien can tim: ";
        cin >> id;
        cin.ignore();

        for (const auto &emp : list) {
            if (emp.getId() == id) {
                cout << "Thong tin nhan vien: ";
                emp.printInfo();
                return;
            }
        }
        cout << "Khong tim thay nhan vien voi ID: " << id << endl;
    }

    void printMenu() const {
        cout << "\n----- MENU -----\n";
        cout << "1. Them nhan vien\n";
        cout << "2. Hien thi danh sach\n";
        cout << "3. Cap nhat luong\n";
        cout << "4. Xoa nhan vien\n";
        cout << "5. Tim nhan vien theo ID\n";
        cout << "6. Thoat\n";
        cout << "----------------\n";
        cout << "Nhap lua chon: ";
    }

    void menu() {
        int choice;
        do {
            printMenu();
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1: addEmployee(); break;
                case 2: showAll(); break;
                case 3: updateSalaryById(); break;
                case 4: deleteById(); break;
                case 5: findById(); break;
                case 6: cout << "Thoat chuong trinh!\n"; break;
                default: cout << "Lua chon khong hop le!\n"; break;
            }
        } while (choice != 6);
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}
