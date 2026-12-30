# School Management System

A console-based **School Management System** built in **C++** for the Programming Fundamentals (PF) semester-1 lab project (CS111L). It manages student records, monthly fees, fee vouchers, and reports, with all data stored in simple text files — no database required.

## Team

| Member | Role | Files | Branch |
|---|---|---|---|
| **Zain** | Team Leader — common structure, file storage, main menu, reports | `main.cpp`, `models.h`, `storage.h`, `storage.cpp`, `reports.h`, `reports.cpp` | `Zain` |
| **Khatija** | Student Management | `student.h`, `student.cpp` | `Khadija` |
| **Hiba** | Fee Management | `fees.h`, `fees.cpp` | `Hiba` |

## Features

### Student Management (Khatija)
- Add / register a new student (auto-generated student ID)
- View all students
- Update a student record
- Delete a student record (with confirmation)
- Register a class and view all classes
- View students by class

### Fee Management (Hiba)
- Submit monthly fee for a student
- Check fee status: **Paid / Unpaid / Partial**
- Check previous dues
- Apply discount and late fine
- Generate and view fee vouchers
- Check voucher status

### Reports (Zain)
- Monthly fee report
- Defaulter list (students with pending dues)
- Paid / unpaid report
- Search student by ID, name, or class

## Project Structure

```
school-management-system/
├── main.cpp        # Main menu and navigation (Zain)
├── models.h        # Common Student and FeeRecord structures (Zain)
├── storage.h       # Common file-handling functions (Zain)
├── storage.cpp     # TXT file save / load implementation (Zain)
├── student.h       # Student Management declarations (Khatija)
├── student.cpp     # Student Management implementation (Khatija)
├── fees.h          # Fee Management declarations (Hiba)
├── fees.cpp        # Fee Management implementation (Hiba)
├── reports.h       # Reports declarations (Zain)
└── reports.cpp     # Reports implementation (Zain)
```

## Common Data Structures

Every member must use these exact field names from `models.h`. Do not rename them, otherwise the parts will not compile together.

```cpp
struct Student {
    int studentID;
    string name;
    string fatherName;
    string dob;          // e.g. "2015-03-15"
    int classNo;         // 1 to 10
    double monthlyFee;
    double admissionFee;
};

struct FeeRecord {
    int voucherID;
    int studentID;
    int month;           // 1 to 12
    int year;            // e.g. 2026
    double monthlyFee;
    double previousDue;
    double discount;
    double fine;
    double paidAmount;
    double remainingBalance;
    string status;       // "Paid", "Unpaid", or "Partial"
};
```

Fee balance formula:

```cpp
remainingBalance = monthlyFee + previousDue + fine - discount - paidAmount;
```

## Data Files

Data is saved in pipe-separated text files, created automatically when the program runs:

| File | Format |
|---|---|
| `students.txt` | `studentID\|name\|fatherName\|dob\|classNo\|monthlyFee\|admissionFee` |
| `fees.txt` | `voucherID\|studentID\|month\|year\|monthlyFee\|previousDue\|discount\|fine\|paidAmount\|remainingBalance\|status` |
| `vouchers.txt` | Same format as `fees.txt` |
| `classes.txt` | One class name per line |

## Menu Contracts

`main.cpp` calls exactly these two functions, so their names must not change:

```cpp
void studentMenu();   // in student.h
void feeMenu();       // in fees.h
```

## How to Compile and Run

```bash
g++ -Wall -Wextra -std=c++17 main.cpp storage.cpp student.cpp fees.cpp reports.cpp -o school.exe
./school.exe
```

## Current Status

- ✅ **Stage 1 done:** `models.h`, `storage.h`, `storage.cpp` — common structures and TXT file storage, tested with save/load.
- 🔄 **In progress:** Student Management (`student.h/.cpp`) and Fee Management (`fees.h/.cpp`).
- ⏳ **Next:** `main.cpp` main menu and `reports.h/.cpp`.

## Team Rules

1. Work only on your own branch and your own files.
2. Do not edit or rename the leader's files (`models.h`, `storage.h`, `storage.cpp`) or another member's files.
3. Use the exact field and function names given above.
4. Save data after every add, update, or delete operation.
5. Test your part before pushing, and write a clear commit message.

## Technology

- **Language:** C++17
- **Storage:** Text files (`.txt`)
- **Type:** Console application

---

*Developed for educational purposes — PF Semester 1, CS111L Programming Fundamentals (Lab).*
