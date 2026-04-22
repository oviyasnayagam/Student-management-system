#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

const string FILE_NAME = "students.dat";

struct Student {
    int id;
    char name[50];
    float gpa;
    int age;
};

// ─── Utility ────────────────────────────────────────────────────────────────

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printHeader(const string& title) {
    cout << "\n========================================\n";
    cout << "   " << title << "\n";
    cout << "========================================\n";
}

void printStudentRow(const Student& s) {
    cout << left
         << setw(8)  << s.id
         << setw(25) << s.name
         << setw(8)  << s.age
         << setw(6)  << fixed << setprecision(2) << s.gpa
         << "\n";
}

void printTableHeader() {
    cout << left
         << setw(8)  << "ID"
         << setw(25) << "Name"
         << setw(8)  << "Age"
         << setw(6)  << "GPA"
         << "\n";
    cout << string(47, '-') << "\n";
}

// ─── Check if ID already exists ─────────────────────────────────────────────

bool idExists(int id) {
    ifstream file(FILE_NAME, ios::binary);
    if (!file) return false;
    Student s;
    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) return true;
    }
    return false;
}

// ─── Add Student ────────────────────────────────────────────────────────────

void addStudent() {
    printHeader("ADD STUDENT");
    Student s;

    cout << "Enter Student ID   : ";
    cin >> s.id;
    if (idExists(s.id)) {
        cout << "Error: A student with ID " << s.id << " already exists.\n";
        pauseScreen();
        return;
    }

    cin.ignore();
    cout << "Enter Name         : ";
    cin.getline(s.name, 50);

    cout << "Enter Age          : ";
    cin >> s.age;

    cout << "Enter GPA (0-4.0)  : ";
    cin >> s.gpa;

    ofstream file(FILE_NAME, ios::binary | ios::app);
    if (!file) {
        cout << "Error: Could not open file.\n";
        pauseScreen();
        return;
    }
    file.write(reinterpret_cast<char*>(&s), sizeof(Student));
    file.close();

    cout << "\nStudent added successfully!\n";
    pauseScreen();
}

// ─── Display All Students ───────────────────────────────────────────────────

void displayAllStudents() {
    printHeader("ALL STUDENTS");
    ifstream file(FILE_NAME, ios::binary);
    if (!file) {
        cout << "No records found.\n";
        pauseScreen();
        return;
    }

    Student s;
    bool found = false;
    printTableHeader();
    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        printStudentRow(s);
        found = true;
    }
    file.close();

    if (!found) cout << "No records found.\n";
    pauseScreen();
}

// ─── Search Student ─────────────────────────────────────────────────────────

void searchStudent() {
    printHeader("SEARCH STUDENT");
    int id;
    cout << "Enter Student ID to search: ";
    cin >> id;

    ifstream file(FILE_NAME, ios::binary);
    if (!file) {
        cout << "No records found.\n";
        pauseScreen();
        return;
    }

    Student s;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            printTableHeader();
            printStudentRow(s);
            found = true;
            break;
        }
    }
    file.close();

    if (!found) cout << "Student with ID " << id << " not found.\n";
    pauseScreen();
}

// ─── Update Student ─────────────────────────────────────────────────────────

void updateStudent() {
    printHeader("UPDATE STUDENT");
    int id;
    cout << "Enter Student ID to update: ";
    cin >> id;

    fstream file(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "No records found.\n";
        pauseScreen();
        return;
    }

    Student s;
    bool found = false;
    streampos pos;

    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            found = true;
            pos = file.tellg() - static_cast<streampos>(sizeof(Student));

            cout << "\nCurrent Record:\n";
            printTableHeader();
            printStudentRow(s);

            cout << "\nEnter new details:\n";
            cin.ignore();
            cout << "Name         : ";
            cin.getline(s.name, 50);
            cout << "Age          : ";
            cin >> s.age;
            cout << "GPA (0-4.0)  : ";
            cin >> s.gpa;

            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&s), sizeof(Student));
            cout << "\nRecord updated successfully!\n";
            break;
        }
    }
    file.close();

    if (!found) cout << "Student with ID " << id << " not found.\n";
    pauseScreen();
}

// ─── Delete Student ─────────────────────────────────────────────────────────

void deleteStudent() {
    printHeader("DELETE STUDENT");
    int id;
    cout << "Enter Student ID to delete: ";
    cin >> id;

    ifstream file(FILE_NAME, ios::binary);
    if (!file) {
        cout << "No records found.\n";
        pauseScreen();
        return;
    }

    const string TEMP_FILE = "temp.dat";
    ofstream temp(TEMP_FILE, ios::binary);
    Student s;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.id == id) {
            found = true;
            cout << "Deleted record:\n";
            printTableHeader();
            printStudentRow(s);
        } else {
            temp.write(reinterpret_cast<char*>(&s), sizeof(Student));
        }
    }
    file.close();
    temp.close();

    if (found) {
        remove(FILE_NAME.c_str());
        rename(TEMP_FILE.c_str(), FILE_NAME.c_str());
        cout << "Student deleted successfully!\n";
    } else {
        remove(TEMP_FILE.c_str());
        cout << "Student with ID " << id << " not found.\n";
    }
    pauseScreen();
}

// ─── Main Menu ──────────────────────────────────────────────────────────────

void showMenu() {
    printHeader("STUDENT MANAGEMENT SYSTEM");
    cout << "  1. Add Student\n";
    cout << "  2. Display All Students\n";
    cout << "  3. Search Student\n";
    cout << "  4. Update Student\n";
    cout << "  5. Delete Student\n";
    cout << "  6. Exit\n";
    cout << "----------------------------------------\n";
    cout << "  Enter your choice: ";
}

int main() {
    int choice;
    do {
        clearScreen();
        showMenu();
        cin >> choice;

        clearScreen();
        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();     break;
            case 4: updateStudent();     break;
            case 5: deleteStudent();     break;
            case 6:
                cout << "\nGoodbye! Exiting...\n\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
                pauseScreen();
        }
    } while (choice != 6);

    return 0;
}
