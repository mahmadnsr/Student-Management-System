#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <cstdio>

using namespace std;

const string FILE_NAME = "students.txt";

class Student {
public:
    int rollNo;
    string name;
    int age;
    string course;

    Student() {}

    Student(int r, string n, int a, string c) {
        rollNo = r;
        name = n;
        age = a;
        course = c;
    }

    string toFileString() const {
        return to_string(rollNo) + "|" + name + "|" +
               to_string(age) + "|" + course;
    }
};

// Function Prototypes
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {

    int choice;

    while (true) {

        cout << "\n====================================\n";
        cout << "   STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice : ";
        if(!(cin >> choice)){
            cin.clear();
            cin.ignore(1000,'\n');
            cout<<"Invalid Input!\n";
            continue;
        }

        switch (choice) {

        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            updateStudent();
            break;

        case 5:
            deleteStudent();
            break;

        case 6:
            cout << "\nThank You!\n";
            return 0;

        default:
            cout << "\nInvalid Choice!\n";
        }
    }
}


void addStudent() {

    ifstream checkFile(FILE_NAME);

    string line;

    int rollNo, age;
    string name, course;

    cout << "\nEnter Roll Number : ";
    cin >> rollNo;
    cin.ignore(1000, '\n');

    // Duplicate Roll Number Check
    while (getline(checkFile, line)) {

        stringstream ss(line);

        string r, n, a, c;

        getline(ss, r, '|');
        getline(ss, n, '|');
        getline(ss, a, '|');
        getline(ss, c);

        if (stoi(r) == rollNo) {
            cout << "\nStudent with this Roll Number already exists!\n";
            checkFile.close();
            return;
        }
    }

    checkFile.close();

    cout << "Enter Name : ";
    getline(cin, name);

    cout << "Enter Age : ";
    cin >> age;
    cin.ignore(1000, '\n');

    cout << "Enter Course : ";
    getline(cin, course);

    Student s(rollNo, name, age, course);

    ofstream file(FILE_NAME, ios::app);

    if (!file) {
        cout << "\nUnable to open file!\n";
        return;
    }

    file << s.toFileString() << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}



void displayStudents() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo student records found!\n";
        return;
    }

    string line;

    cout << "\n===============================================================\n";
    cout << left << setw(10) << "Roll No"
         << setw(25) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Course" << endl;

    cout << "===============================================================\n";

    while (getline(file, line)) {

        stringstream ss(line);

        string roll, name, age, course;

        getline(ss, roll, '|');
        getline(ss, name, '|');
        getline(ss, age, '|');
        getline(ss, course);

        cout << left
             << setw(10) << roll
             << setw(25) << name
             << setw(10) << age
             << setw(20) << course
             << endl;
    }

    file.close();
}




void searchStudent() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    int roll;
    cout << "\nEnter Roll Number to Search : ";
    cin >> roll;

    string line;
    bool found = false;

    while (getline(file, line)) {

        stringstream ss(line);

        string r, name, age, course;

        getline(ss, r, '|');
        getline(ss, name, '|');
        getline(ss, age, '|');
        getline(ss, course);

        if (stoi(r) == roll) {

            cout << "\n========== Student Found ==========\n";

            cout << "Roll Number : " << r << endl;
            cout << "Name        : " << name << endl;
            cout << "Age         : " << age << endl;
            cout << "Course      : " << course << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nStudent Not Found!\n";
    }
}



void updateStudent() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    ofstream temp("temp.txt");

    int roll;
    cout << "\nEnter Roll Number to Update : ";
    cin >> roll;
    cin.ignore(1000, '\n');

    string line;
    bool found = false;

    while (getline(file, line)) {

        stringstream ss(line);

        string r, name, age, course;

        getline(ss, r, '|');
        getline(ss, name, '|');
        getline(ss, age, '|');
        getline(ss, course);

        if (stoi(r) == roll) {

            found = true;

            cout << "\nEnter New Name : ";
            getline(cin, name);

            cout << "Enter New Age : ";
            getline(cin, age);

            cout << "Enter New Course : ";
            getline(cin, course);

            temp << r << "|"
                 << name << "|"
                 << age << "|"
                 << course << endl;

            cout << "\nStudent Updated Successfully!\n";
        }
        else {

            temp << r << "|"
                 << name << "|"
                 << age << "|"
                 << course << endl;
        }
    }

    file.close();
    temp.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (!found) {
        cout << "\nStudent Not Found!\n";
    }
}



void deleteStudent() {

    ifstream file(FILE_NAME);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    ofstream temp("temp.txt");

    int roll;
    cout << "\nEnter Roll Number to Delete : ";
    cin >> roll;

    string line;
    bool found = false;

    while (getline(file, line)) {

        stringstream ss(line);

        string r, name, age, course;

        getline(ss, r, '|');
        getline(ss, name, '|');
        getline(ss, age, '|');
        getline(ss, course);

        if (stoi(r) == roll) {

            found = true;
            cout << "\nStudent Deleted Successfully!\n";
            continue;   // Skip writing this record
        }

        temp << r << "|"
             << name << "|"
             << age << "|"
             << course << endl;
    }

    file.close();
    temp.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (!found) {
        cout << "\nStudent Not Found!\n";
    }
}