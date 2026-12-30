<div align="center">

# 🎓 School Management System

### A simple, smart console system for student records, monthly fees, vouchers & reports

Built in **C++** for the **Programming Fundamentals (PF) — Semester 1 Lab (CS111L)** team project.
All data is stored in simple **text files** — no database required.

<br>

![Language](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Course](https://img.shields.io/badge/Course-PF%20Semester%201-2E7D32?style=for-the-badge)
![Storage](https://img.shields.io/badge/Storage-TXT%20Files-F57C00?style=for-the-badge)

</div>

---

## 📌 Table of Contents

- [💡 Main Idea](#-main-idea)
- [👥 Our Team](#-our-team)
- [✨ Features](#-features)
- [🧭 How the System Works](#-how-the-system-works)
- [🗂️ Project Structure](#️-project-structure)
- [🧱 Data Structures](#-data-structures)
- [💾 Data Files](#-data-files)
- [🧮 Fee Formula & Status](#-fee-formula--status)
- [🚀 How to Run](#-how-to-run)

---

## 💡 Main Idea

Think of a school office register — but on a computer. 📒➡️💻

| In a paper register | In this system |
|---|---|
| Student names written by hand | Student records saved in `students.txt` |
| Fee entries in a notebook | Fee records saved in `fees.txt` |
| Paper fee slips | Fee vouchers saved in `vouchers.txt` |
| Searching pages manually | Instant search & reports from the menu |

**One program, three modules, one team** — student management, fee management, and reports all work together through shared files and shared structures.

---

## 👥 Our Team

| Member | Role | Responsibility | Files | Branch |
|---|---|---|---|---|
| 👑 **Zain** | **Team Leader** | Common structure, file storage, main menu & reports | `main.cpp` · `models.h` · `storage.h` · `storage.cpp` · `reports.h` · `reports.cpp` | `Zain` |
| 🎒 **Khatija** | Student Management | Student registration, classes, update & delete | `student.h` · `student.cpp` | `Khadija` |
| 💰 **Hiba** | Fee Management | Fee submission, dues, discounts, fines & vouchers | `fees.h` · `fees.cpp` | `Hiba` |

> 🔑 **Menu contracts** — the main menu connects to each module through exactly these functions:
>
> ```cpp
> void studentMenu();   // student.h
> void feeMenu();       // fees.h
> ```

---

## ✨ Features

<table>
<tr>
<td width="33%" valign="top">

### 🎒 Student Management

- ➕ Add / register a student (auto ID)
- 👀 View all students
- ✏️ Update a student record
- 🗑️ Delete with confirmation
- 🏫 Register a class
- 📋 View all classes
- 🔍 View students by class

</td>
<td width="33%" valign="top">

### 💰 Fee Management

- 🧾 Submit monthly fee
- ✅ Paid / Unpaid / Partial status
- ⏳ Previous dues tracking
- 🏷️ Discount support
- ⚠️ Late fine support
- 🎫 Generate fee voucher
- 🔎 View & check vouchers

</td>
<td width="33%" valign="top">

### 📊 Reports

- 📅 Monthly fee report
- 🚨 Defaulter list
- ✅ Paid students report
- ❌ Unpaid students report
- 💸 Pending dues report
- 🔍 Search by ID / name / class

</td>
</tr>
</table>

---

## 🧭 How the System Works

```mermaid
flowchart TD
    A["🏠 Main Menu<br/>(main.cpp)"] --> B["🎒 Student Menu<br/>studentMenu()"]
    A --> C["💰 Fee Menu<br/>feeMenu()"]
    A --> D["📊 Reports Menu<br/>(reports.cpp)"]
    B --> E["🧱 models.h + storage.h/.cpp<br/>Shared structures & file handling"]
    C --> E
    D --> E
    E --> F[("📄 students.txt")]
    E --> G[("📄 fees.txt")]
    E --> H[("📄 vouchers.txt")]
    E --> I[("📄 classes.txt")]
```

**Example flow:**

1. 🎒 **Student module** adds *Ali Khan*, Class 5, monthly fee Rs. 5,000 → saved in `students.txt` with ID `1001`.
2. 💰 **Fee module** takes Ali's March fee: Rs. 5,000 − Rs. 500 discount = **Rs. 4,500 paid** → status **Paid**, voucher `5001` generated.
3. 📊 **Reports module** shows Ali in the paid list — and anyone who has not paid appears in the defaulter list.

---

## 🗂️ Project Structure

```text
school-management-system/
│
├── 🏠 main.cpp        # Main menu and navigation
├── 🧱 models.h        # Student & FeeRecord structures
├── 💾 storage.h       # File-handling declarations    
├── 💾 storage.cpp     # TXT save / load implementation
│
├── 🎒 student.h       # Student module declarations   
├── 🎒 student.cpp     # Student management logic      
│
├── 💰 fees.h          # Fee module declarations
├── 💰 fees.cpp        # Fee & voucher logic    
│
├── 📊 reports.h       # Reports declarations     
└── 📊 reports.cpp     # Reports implementation   
```

---

## 🧱 Data Structures

Defined once in `models.h` and used by **every module** — nobody recreates or renames these fields.

<details>
<summary><b>🎒 Student</b> — click to expand</summary>

```cpp
struct Student {
    int    studentID;     // e.g. 1001 (auto-generated)
    string name;          // e.g. "Ali Khan"
    string fatherName;    // e.g. "Ahmed Khan"
    string dob;           // e.g. "2015-03-15"
    int    classNo;       // 1 to 10
    double monthlyFee;    // e.g. 5000
    double admissionFee;  // e.g. 10000
};
```

</details>

<details>
<summary><b>💰 FeeRecord</b> — click to expand</summary>

```cpp
struct FeeRecord {
    int    voucherID;         // e.g. 5001 (auto-generated)
    int    studentID;         // whose fee this is
    int    month;             // 1 to 12
    int    year;              // e.g. 2026
    double monthlyFee;
    double previousDue;
    double discount;
    double fine;
    double paidAmount;
    double remainingBalance;
    string status;            // "Paid", "Unpaid" or "Partial"
};
```

</details>

---

## 💾 Data Files

Each record is one line, fields separated by `|`.

| File | Format | Example |
|---|---|---|
| `students.txt` | `studentID\|name\|fatherName\|dob\|classNo\|monthlyFee\|admissionFee` | `1001\|Ali Khan\|Ahmed Khan\|2015-03-15\|5\|5000\|10000` |
| `fees.txt` | `voucherID\|studentID\|month\|year\|monthlyFee\|previousDue\|discount\|fine\|paidAmount\|remainingBalance\|status` | `5001\|1001\|3\|2026\|5000\|0\|500\|0\|4500\|0\|Paid` |
| `vouchers.txt` | Same format as `fees.txt` | `5001\|1001\|3\|2026\|5000\|0\|500\|0\|4500\|0\|Paid` |
| `classes.txt` | One class name per line | `Class 5` |

### 🔧 Ready storage functions (`storage.h`)

```cpp
vector<Student>   loadStudents();
bool              saveStudents(const vector<Student>& students);

vector<FeeRecord> loadFeeRecords();
bool              saveFeeRecords(const vector<FeeRecord>& records);

vector<FeeRecord> loadVouchers();
bool              saveVouchers(const vector<FeeRecord>& vouchers);

vector<string>    loadClasses();
bool              saveClasses(const vector<string>& classes);

int findStudentIndexById(const vector<Student>& students, int studentID);
int getNextStudentId(const vector<Student>& students);   // first ID: 1001
int getNextVoucherID(const vector<FeeRecord>& records);  // first voucher: 5001
```

---

## 🧮 Fee Formula & Status

```cpp
remainingBalance = monthlyFee + previousDue + fine - discount - paidAmount;
```

| Condition | Status |
|---|---|
| `remainingBalance <= 0` | ✅ **Paid** |
| `paidAmount == 0` and balance remains | ❌ **Unpaid** |
| Some amount paid, balance remains | 🟡 **Partial** |

> 📝 Example: Fee Rs. 5,000 + previous due Rs. 1,000 + fine Rs. 200 − paid Rs. 3,000 = **Rs. 3,200 remaining → Partial**.

---

## 🚀 How to Run

**Requirements:** any C++17 compiler (e.g. `g++`).

```bash
# 1. Compile all modules together
g++ -Wall -Wextra -std=c++17 main.cpp storage.cpp student.cpp fees.cpp reports.cpp -o school.exe

# 2. Run
./school.exe
```

---

<div align="center">

### 🎓 School Management System

*PF Semester 1 · CS111L · Team Project*

⭐ Made with teamwork and C++

</div>
