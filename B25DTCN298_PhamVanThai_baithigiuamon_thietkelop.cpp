#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Lop Employee: luu thong tin nhan vien
class Employee {
private:
    int id;
    string name;
    float salary;

public:
    // Ham tao khong tham so
    Employee() : id(0), name(""), salary(0.0f) {}

    // Ham tao co tham so
    Employee(int id, const string& name, float salary)
        : id(id), name(name), salary(salary) {}

    // Nhap ten va luong (id da duoc set tu ben ngoai)
    void input() {
        cout << "Nhap ten nhan vien: ";
        getline(cin >> ws, name);

        cout << "Nhap luong: ";
        cin >> salary;

        while (cin.fail() || salary < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Luong khong hop le. Nhap lai luong (>= 0): ";
            cin >> salary;
        }
    }

    // Hien thi thong tin theo dinh dang: ID: 3001 - Ten: Nguyen Van B - Luong: 12000000
    void printInfo() const {
        cout << "ID: " << id << " - Ten: " << name << " - Luong: " << salary << endl;
    }

    // Tra ve ma nhan vien
    int getId() const {
        return id;
    }

    // Cap nhat luong
    void setSalary(float newSalary) {
        salary = newSalary;
    }

    // Set ma nhan vien
    void setId(int newId) {
        id = newId;
    }
};

// Lop EmployeeManager: quan ly danh sach nhan vien
class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;

    // Tim vi tri nhan vien theo id, tra ve index hoac -1 neu khong tim thay
    int findIndexById(int id) {
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i].getId() == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    // Khoi tao nextId = 3001
    EmployeeManager() : nextId(3001) {}

    // Them nhan vien moi
    void addEmployee() {
        cout << "\n===== THEM NHAN VIEN MOI =====" << endl;
        
        Employee emp;
        emp.setId(nextId);
        cout << "Ma nhan vien duoc cap: " << nextId << endl;
        
        emp.input();
        list.push_back(emp);
        nextId++;
        
        cout << "Them nhan vien thanh cong!" << endl;
    }

    // Hien thi danh sach nhan vien
    void showAll() const {
        cout << "\n===== DANH SACH NHAN VIEN =====" << endl;
        
        if (list.empty()) {
            cout << "Danh sach nhan vien dang rong." << endl;
            return;
        }

        for (size_t i = 0; i < list.size(); i++) {
            list[i].printInfo();
        }
        cout << "================================" << endl;
    }

    // Cap nhat luong theo id
    void updateSalaryById() {
        cout << "\n===== CAP NHAT LUONG =====" << endl;
        
        int id;
        cout << "Nhap ma nhan vien can cap nhat luong: ";
        cin >> id;

        while (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ma nhan vien khong hop le. Nhap lai: ";
            cin >> id;
        }

        int idx = findIndexById(id);
        if (idx == -1) {
            cout << "Khong tim thay nhan vien co ma: " << id << endl;
            return;
        }

        float newSalary;
        cout << "Nhap luong moi: ";
        cin >> newSalary;
        
        while (cin.fail() || newSalary < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Luong khong hop le. Nhap lai luong (>= 0): ";
            cin >> newSalary;
        }

        list[idx].setSalary(newSalary);
        cout << "Cap nhat luong thanh cong!" << endl;
    }

    // Xoa nhan vien theo id
    void deleteById() {
        cout << "\n===== XOA NHAN VIEN =====" << endl;
        
        int id;
        cout << "Nhap ma nhan vien can xoa: ";
        cin >> id;

        while (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ma nhan vien khong hop le. Nhap lai: ";
            cin >> id;
        }

        int idx = findIndexById(id);
        if (idx == -1) {
            cout << "Khong tim thay nhan vien co ma: " << id << endl;
            return;
        }

        list.erase(list.begin() + idx);
        cout << "Xoa nhan vien thanh cong!" << endl;
    }

    // Menu chinh
    void menu() {
        int choice = 0;
        
        do {
            cout << "\n----- MENU -----" << endl;
            cout << "1. Them nhan vien" << endl;
            cout << "2. Hien thi danh sach" << endl;
            cout << "3. Cap nhat luong" << endl;
            cout << "4. Xoa nhan vien" << endl;
            cout << "5. Thoat" << endl;
            cout << "----------------" << endl;
            cout << "Chon chuc nang (1-5): ";

            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Lua chon khong hop le. Vui long nhap so tu 1 den 5." << endl;
                continue;
            }

            switch (choice) {
                case 1:
                    addEmployee();
                    break;
                case 2:
                    showAll();
                    break;
                case 3:
                    updateSalaryById();
                    break;
                case 4:
                    deleteById();
                    break;
                case 5:
                    cout << "\nCam on ban da su dung chuong trinh!" << endl;
                    break;
                default:
                    cout << "Lua chon khong hop le. Vui long nhap tu 1 den 5." << endl;
                    break;
            }

        } while (choice != 5);
    }
};

// Ham main: chi tao doi tuong EmployeeManager va goi menu()
int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}
