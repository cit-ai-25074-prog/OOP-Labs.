// Assignment 4 (Lab 05): const data members, const member functions,
// pointer to objects and array of objects
#include <iostream>
#include <string>
using namespace std;

// ============================================================
// Task 01: Employee class
// ============================================================
class Employee {
private:
    int employeeId;
    string name;
    string designation;
    int hourlyPayRate;
    int numberOfHoursWorked;
    const int WEEKLY_WORKING_HOURS;   // constant data member

public:
    // Default constructor (const member initialized in initializer list)
    Employee() : WEEKLY_WORKING_HOURS(40) {
        employeeId = 0;
        name = "";
        designation = "";
        hourlyPayRate = 0;
        numberOfHoursWorked = 0;
    }

    // Parametrized constructor
    Employee(int id, string n, string desig, int rate, int hours)
        : WEEKLY_WORKING_HOURS(40) {
        employeeId = id;
        name = n;
        designation = desig;
        hourlyPayRate = rate;
        numberOfHoursWorked = hours;
    }

    // Destructor
    ~Employee() {
        cout << "Employee object destroyed: " << name << endl;
    }

    // Accessors
    int getEmployeeId() const { return employeeId; }
    string getName() const { return name; }
    string getDesignation() const { return designation; }
    int getHourlyPayRate() const { return hourlyPayRate; }
    int getNumberOfHoursWorked() const { return numberOfHoursWorked; }

    // Mutators
    void setEmployeeId(int id) { employeeId = id; }
    void setName(string n) { name = n; }
    void setDesignation(string desig) { designation = desig; }
    void setHourlyPayRate(int rate) { hourlyPayRate = rate; }
    void setNumberOfHoursWorked(int hours) { numberOfHoursWorked = hours; }

    // Overtime pay: extra hours are paid at 1.5 times the hourly rate
    int calculateOverTime() const {
        if (numberOfHoursWorked > WEEKLY_WORKING_HOURS) {
            int extraHours = numberOfHoursWorked - WEEKLY_WORKING_HOURS;
            return (extraHours * hourlyPayRate * 3) / 2;
        }
        return 0;
    }

    // Weekly salary = regular pay + overtime pay
    int calculateWeeklySalary() const {
        if (numberOfHoursWorked > WEEKLY_WORKING_HOURS)
            return WEEKLY_WORKING_HOURS * hourlyPayRate + calculateOverTime();
        return numberOfHoursWorked * hourlyPayRate;
    }

    // Monthly salary = 4 weeks
    int calculateMonthlySalary() const {
        return calculateWeeklySalary() * 4;
    }
};

void printEmployee(const Employee &e) {
    cout << "ID: " << e.getEmployeeId() << ", Name: " << e.getName()
         << ", Designation: " << e.getDesignation() << endl;
    cout << "Hours worked: " << e.getNumberOfHoursWorked()
         << ", Rate: " << e.getHourlyPayRate() << endl;
    cout << "Overtime pay: " << e.calculateOverTime() << endl;
    cout << "Weekly salary: " << e.calculateWeeklySalary() << endl;
    cout << "Monthly salary: " << e.calculateMonthlySalary() << endl;
    cout << "-----------------------------" << endl;
}

// Task 02: Box class
class Box {
private:
    int length;
    int width;
    int height;

public:
    Box();
    Box(int l, int w, int h);
    ~Box();

    void setLength(int l);
    void setWidth(int w);
    void setHeight(int h);
    int getLength() const;
    int getWidth() const;
    int getHeight() const;
    int getVolume() const;
};

Box::Box() : length(0), width(0), height(0) {}
Box::Box(int l, int w, int h) : length(l), width(w), height(h) {}
Box::~Box() {}

void Box::setLength(int l) { length = l; }
void Box::setWidth(int w) { width = w; }
void Box::setHeight(int h) { height = h; }
int Box::getLength() const { return length; }
int Box::getWidth() const { return width; }
int Box::getHeight() const { return height; }
int Box::getVolume() const { return length * width * height; }

// bubble sort, ascending by volume
void sortArray(Box* boxArray, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (boxArray[j].getVolume() > boxArray[j + 1].getVolume()) {
                Box temp = boxArray[j];
                boxArray[j] = boxArray[j + 1];
                boxArray[j + 1] = temp;
            }
        }
    }
}

// ============================================================
// main: demonstrates Task 01
// ============================================================
int main() {
    // Normal objects
    Employee e1(1, "Ali", "Engineer", 100, 52);
    Employee e2;
    e2.setEmployeeId(2);
    e2.setName("Sara");
    e2.setDesignation("Accountant");
    e2.setHourlyPayRate(120);
    e2.setNumberOfHoursWorked(35);

    printEmployee(e1);
    printEmployee(e2);

    // Pointer to object
    Employee *ptr = new Employee(3, "Omar", "Manager", 200, 45);
    printEmployee(*ptr);
    delete ptr;   // avoid memory leak
    ptr = nullptr;

    // Array of objects (dynamic)
    Employee *arr = new Employee[2];
    arr[0].setName("Zahra");
    arr[0].setEmployeeId(4);
    arr[0].setDesignation("Designer");
    arr[0].setHourlyPayRate(150);
    arr[0].setNumberOfHoursWorked(40);
    arr[1].setName("Hassan");
    arr[1].setEmployeeId(5);
    arr[1].setDesignation("Tester");
    arr[1].setHourlyPayRate(90);
    arr[1].setNumberOfHoursWorked(48);
    for (int i = 0; i < 2; i++)
        printEmployee(arr[i]);
    delete[] arr;   // avoid memory leak
    arr = nullptr;

    // Task 02
    int size;
    cout << "How many boxes? ";
    cin >> size;

    Box* boxes = new Box[size];

    for (int i = 0; i < size; i++) {
        int l, w, h;
        cout << "Box " << i + 1 << " (length width height): ";
        cin >> l >> w >> h;
        boxes[i].setLength(l);
        boxes[i].setWidth(w);
        boxes[i].setHeight(h);
    }

    sortArray(boxes, size);

    cout << "Sorted by volume:" << endl;
    for (int i = 0; i < size; i++)
        cout << boxes[i].getLength() << " x " << boxes[i].getWidth() << " x "
             << boxes[i].getHeight() << " = " << boxes[i].getVolume() << endl;

    delete[] boxes;

    return 0;
}
