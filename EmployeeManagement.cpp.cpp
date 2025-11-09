#include <iostream>
#include <cstring>
#include <string>
using namespace std;
class Employee {
private:
    char* name;
    int id;
    float salary;
    static int count;
    static const string companyName;
public:
    Employee(const char* n, int i, float s) : id(i), salary(s) {
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
        count++;
    }
    Employee(const Employee& e) {
        name = new char[strlen(e.name) + 1];
        strcpy_s(name, strlen(e.name) + 1, e.name);
        id = e.id;
        salary = e.salary;
        count++;
    }

    ~Employee() {
        delete[] name;
        count--;
    }

    void display() const {
        cout << "Company: " << companyName << endl;
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Salary: $" << salary << endl;
        cout << "------------------" << endl;
    }

    static void total() {
        cout << "Total Employees: " << count << endl;
    }

    void updateSalary(float s) {
        cout << name << "'s salary updated from $" << salary << " to $" << s << endl;
        this->salary = s;
    }

    Employee bonus(float p) const {
        Employee temp(*this);
        temp.salary += (salary * p / 100);
        return temp;
    }

    void changeName(const char* n) {
        delete[] name;
        name = new char[strlen(n) + 1];
        strcpy_s(name, strlen(n) + 1, n);
    }
};
int Employee::count = 0;
const string Employee::companyName = "TechSolutions";
void show(const Employee& e) {
    e.display();
}
int main() {
    Employee* e1 = new Employee("amna", 101, 50000);
    Employee* e2 = new Employee("Saleha", 102, 60000);
    e1->display();
    e2->display();
    Employee::total();
    show(*e1);
    Employee e3 = e2->bonus(10);
    cout << "After Bonus:\n";
    e3.display();
    Employee e4 = *e1;
    e1->changeName("Ahmed");
    e1->updateSalary(70000);
    cout << "\nModified Original:\n";
    e1->display();
    cout << "Copied:\n";
    e4.display();
    delete e1;
    delete e2;
    Employee::total();
    return 0;
}
