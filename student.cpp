#include "student.h"

#include <cctype>
#include <iostream>
#include <limits>
using namespace std;

// Helper: trims leading and trailing whitespace from user input.
static string trimInput(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Helper: checks that a text field is not empty and does not contain '|'.
static bool isValidText(const string& text) {
    return !text.empty() && text.find('|') == string::npos;
}

// Helper: checks basic YYYY-MM-DD date of birth format.
static bool isValidDob(const string& dob) {
    if (dob.length() != 10) {
        return false;
    }
    if (dob[4] != '-' || dob[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!isdigit(static_cast<unsigned char>(dob[i]))) {
            return false;
        }
    }
    int month = stoi(dob.substr(5, 2));
    int day = stoi(dob.substr(8, 2));
    if (month < 1 || month > 12 || day < 1 || day > 31) {
        return false;
    }
    return true;
}

// Helper: checks that a class name is exactly "Class 1" through "Class 10".
static bool isValidClassName(const string& className) {
    for (int i = 1; i <= 10; ++i) {
        if (className == "Class " + to_string(i)) {
            return true;
        }
    }
    return false;
}

// Helper: prints one student record in a readable two-line format.
static void printStudent(const Student& s) {
    cout << "ID: " << s.studentID
         << " | Name: " << s.name
         << " | Father: " << s.fatherName << endl;
    cout << "DOB: " << s.dob
         << " | Class: " << s.classNo
         << " | Monthly Fee: " << s.monthlyFee
         << " | Admission Fee: " << s.admissionFee << endl;
    cout << "------------------------------------------------------------" << endl;
}

// Main menu loop for the Student Management module.
// Repeats until the user selects 0 (Back).
void studentMenu() {
    int choice = -1;

    do {
        cout << "\n===== Student Management =====" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. View All Students" << endl;
        cout << "3. Update Student" << endl;
        cout << "4. Delete Student" << endl;
        cout << "5. Register Class" << endl;
        cout << "6. View All Classes" << endl;
        cout << "7. View Students by Class" << endl;
        cout << "0. Back" << endl;
        cout << "Enter your choice: ";

        // Handle non-numeric input (e.g., letters) without crashing or looping forever.
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Please try again." << endl;
            choice = -1;
            continue;
        }

        // Remove leftover newline/characters so getline() works properly in sub-functions.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewAllStudents();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                registerClass();
                break;
            case 6:
                viewAllClasses();
                break;
            case 7:
                viewStudentsByClass();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    } while (choice != 0);
}

// Stage 2: Register a new student with automatic unique ID and save to students.txt.
void addStudent() {
    vector<Student> students = loadStudents();
    Student s;

    // Always generate the unique ID using the leader's helper function (starts at 1001).
    s.studentID = getNextStudentId(students);

    // Note: studentMenu() already cleared the leftover newline after cin >> choice.
    cout << "Enter student name: ";
    getline(cin, s.name);
    s.name = trimInput(s.name);
    if (!isValidText(s.name)) {
        cout << "Error: Student name cannot be empty or contain '|'." << endl;
        return;
    }

    cout << "Enter father name: ";
    getline(cin, s.fatherName);
    s.fatherName = trimInput(s.fatherName);
    if (!isValidText(s.fatherName)) {
        cout << "Error: Father name cannot be empty or contain '|'." << endl;
        return;
    }

    cout << "Enter date of birth (YYYY-MM-DD): ";
    getline(cin, s.dob);
    s.dob = trimInput(s.dob);
    if (!isValidText(s.dob) || !isValidDob(s.dob)) {
        cout << "Error: Invalid date of birth. Use format YYYY-MM-DD (no '|')." << endl;
        return;
    }

    cout << "Enter class (1-10): ";
    if (!(cin >> s.classNo)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid class number. Must be a number from 1 to 10." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (s.classNo < 1 || s.classNo > 10) {
        cout << "Error: Class must be between 1 and 10." << endl;
        return;
    }

    cout << "Enter monthly fee: ";
    if (!(cin >> s.monthlyFee)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid monthly fee. Must be a number 0 or more." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (s.monthlyFee < 0) {
        cout << "Error: Monthly fee cannot be negative." << endl;
        return;
    }

    cout << "Enter admission fee: ";
    if (!(cin >> s.admissionFee)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid admission fee. Must be a number 0 or more." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (s.admissionFee < 0) {
        cout << "Error: Admission fee cannot be negative." << endl;
        return;
    }

    students.push_back(s);
    if (!saveStudents(students)) {
        cout << "Error: Could not save student data." << endl;
        return;
    }

    cout << "Student added successfully. Student ID: " << s.studentID << endl;
}

// Stage 2: Load and display all students. View functions never save.
void viewAllStudents() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "No students found." << endl;
        return;
    }

    cout << "\n===== All Students =====" << endl;
    for (size_t i = 0; i < students.size(); ++i) {
        printStudent(students[i]);
    }
}

// Stage 3: Update an existing student's details without changing studentID.
void updateStudent() {
    int studentID = 0;
    cout << "Enter student ID to update: ";
    if (!(cin >> studentID)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid student ID." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Student> students = loadStudents();
    int index = findStudentIndexById(students, studentID);

    if (index == -1) {
        cout << "Student not found." << endl;
        return;
    }

    cout << "\nCurrent student details:" << endl;
    printStudent(students[index]);

    // Copy into a temporary struct so invalid input does not corrupt the existing record.
    Student updated = students[index];

    cout << "Enter new student name: ";
    getline(cin, updated.name);
    updated.name = trimInput(updated.name);
    if (!isValidText(updated.name)) {
        cout << "Error: Student name cannot be empty or contain '|'." << endl;
        return;
    }

    cout << "Enter new father name: ";
    getline(cin, updated.fatherName);
    updated.fatherName = trimInput(updated.fatherName);
    if (!isValidText(updated.fatherName)) {
        cout << "Error: Father name cannot be empty or contain '|'." << endl;
        return;
    }

    cout << "Enter new date of birth (YYYY-MM-DD): ";
    getline(cin, updated.dob);
    updated.dob = trimInput(updated.dob);
    if (!isValidText(updated.dob) || !isValidDob(updated.dob)) {
        cout << "Error: Invalid date of birth. Use format YYYY-MM-DD (no '|')." << endl;
        return;
    }

    cout << "Enter new class (1-10): ";
    if (!(cin >> updated.classNo)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid class number. Must be a number from 1 to 10." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (updated.classNo < 1 || updated.classNo > 10) {
        cout << "Error: Class must be between 1 and 10." << endl;
        return;
    }

    cout << "Enter new monthly fee: ";
    if (!(cin >> updated.monthlyFee)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid monthly fee. Must be a number 0 or more." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (updated.monthlyFee < 0) {
        cout << "Error: Monthly fee cannot be negative." << endl;
        return;
    }

    cout << "Enter new admission fee: ";
    if (!(cin >> updated.admissionFee)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid admission fee. Must be a number 0 or more." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (updated.admissionFee < 0) {
        cout << "Error: Admission fee cannot be negative." << endl;
        return;
    }

    // studentID is never changed during update.
    students[index] = updated;
    if (!saveStudents(students)) {
        cout << "Error: Could not save student data." << endl;
        return;
    }

    cout << "Student updated successfully." << endl;
}

// Stage 3: Delete a student only after explicit y/Y confirmation.
void deleteStudent() {
    int studentID = 0;
    cout << "Enter student ID to delete: ";
    if (!(cin >> studentID)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid student ID." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Student> students = loadStudents();
    int index = findStudentIndexById(students, studentID);

    if (index == -1) {
        cout << "Student not found." << endl;
        return;
    }

    cout << "\nStudent to delete:" << endl;
    printStudent(students[index]);

    cout << "Are you sure? (y/n): ";
    string confirm;
    getline(cin, confirm);
    confirm = trimInput(confirm);

    if (confirm == "y" || confirm == "Y") {
        students.erase(students.begin() + index);
        if (!saveStudents(students)) {
            cout << "Error: Could not save student data." << endl;
            return;
        }
        cout << "Student deleted successfully." << endl;
    } else {
        cout << "Delete cancelled." << endl;
    }
}

// Stage 4: Register a class ("Class 1" to "Class 10"), blocking duplicates.
void registerClass() {
    vector<string> classes = loadClasses();
    string className;

    cout << "Enter class name (Class 1 to Class 10): ";
    getline(cin, className);
    className = trimInput(className);

    if (!isValidText(className) || !isValidClassName(className)) {
        cout << "Error: Enter a valid class name from Class 1 to Class 10 (no '|')." << endl;
        return;
    }

    for (size_t i = 0; i < classes.size(); ++i) {
        if (classes[i] == className) {
            cout << "Class already exists." << endl;
            return;
        }
    }

    classes.push_back(className);
    if (!saveClasses(classes)) {
        cout << "Error: Could not save class data." << endl;
        return;
    }

    cout << "Class registered successfully." << endl;
}

// Stage 4: Display all registered classes. View functions never save.
void viewAllClasses() {
    vector<string> classes = loadClasses();

    if (classes.empty()) {
        cout << "No classes found." << endl;
        return;
    }

    cout << "\n===== All Classes =====" << endl;
    for (size_t i = 0; i < classes.size(); ++i) {
        cout << (i + 1) << ". " << classes[i] << endl;
    }
}

// Stage 4: Display only students belonging to the given class number (1-10).
void viewStudentsByClass() {
    int classNo = 0;
    cout << "Enter class number (1-10): ";
    if (!(cin >> classNo)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: Invalid class number. Must be a number from 1 to 10." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (classNo < 1 || classNo > 10) {
        cout << "Error: Class must be between 1 and 10." << endl;
        return;
    }

    vector<Student> students = loadStudents();
    int count = 0;

    cout << "\n===== Students in Class " << classNo << " =====" << endl;
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].classNo == classNo) {
            printStudent(students[i]);
            ++count;
        }
    }

    if (count == 0) {
        cout << "No students found in this class." << endl;
    }
}
