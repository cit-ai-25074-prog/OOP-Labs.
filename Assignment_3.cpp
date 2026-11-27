// Assignment 3 (Lab 04): Classes, Objects, Constructors and Destructors
#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Task 01: Date class
// ============================================================
class Date {
private:
    int month;
    int day;
    int year;

    string getMonthName() const {
        string names[12] = {"January", "February", "March", "April", "May", "June",
                            "July", "August", "September", "October", "November", "December"};
        return names[month - 1];
    }

public:
    // Default constructor
    Date() {
        month = 1;
        day = 1;
        year = 2000;
    }

    // Mutators with input validation
    void setMonth(int m) {
        if (m >= 1 && m <= 12)
            month = m;
        else
            cout << "Invalid month! Month must be between 1 and 12.\n";
    }

    void setDay(int d) {
        if (d >= 1 && d <= 31)
            day = d;
        else
            cout << "Invalid day! Day must be between 1 and 31.\n";
    }

    void setYear(int y) {
        year = y;
    }

    // Form 1: 12/25/2012
    void printForm1() const {
        cout << month << "/" << day << "/" << year << endl;
    }

    // Form 2: December 25, 2012
    void printForm2() const {
        cout << getMonthName() << " " << day << ", " << year << endl;
    }

    // Form 3: 25 December 2012
    void printForm3() const {
        cout << day << " " << getMonthName() << " " << year << endl;
    }
};

// ============================================================
// Task 02: Employee class
// ============================================================
class Employee {
private:
    string name;
    int idNumber;
    string department;
    string position;

public:
    // Constructor 1: all values
    Employee(string n, int id, string dept, string pos) {
        name = n;
        idNumber = id;
        department = dept;
        position = pos;
    }

    // Constructor 2: name and ID only
    Employee(string n, int id) {
        name = n;
        idNumber = id;
        department = "";
        position = "";
    }

    // Default constructor
    Employee() {
        name = "";
        idNumber = 0;
        department = "";
        position = "";
    }

    // Mutators
    void setName(string n) { name = n; }
    void setIdNumber(int id) { idNumber = id; }
    void setDepartment(string dept) { department = dept; }
    void setPosition(string pos) { position = pos; }

    // Accessors
    string getName() const { return name; }
    int getIdNumber() const { return idNumber; }
    string getDepartment() const { return department; }
    string getPosition() const { return position; }
};

// ============================================================
// main: demonstrates both tasks
// ============================================================
int main() {
    // ---------- Task 01 ----------
    cout << "===== Task 01: Date =====\n";
    Date d;
    int m, dd, y;

    cout << "Enter month (1-12): ";
    cin >> m;
    cout << "Enter day (1-31): ";
    cin >> dd;
    cout << "Enter year: ";
    cin >> y;

    d.setMonth(m);
    d.setDay(dd);
    d.setYear(y);

    cout << "\nThe date in three forms:\n";
    d.printForm1();
    d.printForm2();
    d.printForm3();

    // ---------- Task 02 ----------
    cout << "\n===== Task 02: Employee =====\n";
    Employee e1("Susan Meyers", 47899, "Accounting", "Vice President");
    Employee e2("Mark Jones", 39119);
    e2.setDepartment("IT");
    e2.setPosition("Programmer");
    Employee e3;
    e3.setName("Jay Rogers");
    e3.setIdNumber(81447);
    e3.setDepartment("Manufacturing");
    e3.setPosition("Engineer");
    Employee e4("Lionel Messi", 52362, "HR", "Manager");
    Employee e5("Roger Federer", 54124, "Finance", "Auditor");

    Employee list[5] = {e1, e2, e3, e4, e5};

    cout << "Name\t\t\tID\tDepartment\tPosition\n";
    cout << "--------------------------------------------------------------\n";
    for (int i = 0; i < 5; i++) {
        cout << list[i].getName() << "\t\t" << list[i].getIdNumber() << "\t"
             << list[i].getDepartment() << "\t" << list[i].getPosition() << endl;
    }

    return 0;
}
