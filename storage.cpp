#include "storage.h"

#include <fstream>
#include <sstream>
using namespace std;

// Removes '|' and line breaks so a single field never breaks the '|' file format.
static string cleanField(string text) {
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '|' || text[i] == '\r' || text[i] == '\n') {
            text[i] = ' ';
        }
    }
    return text;
}

// Trims leading and trailing whitespace from a parsed field.
static string trimText(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

vector<Student> loadStudents() {
    vector<Student> students;
    ifstream inFile(STUDENTS_FILE);

    // If the file does not exist yet, return an empty list instead of failing.
    if (!inFile.is_open()) {
        return students;
    }

    string line;
    while (getline(inFile, line)) {
        line = trimText(line);
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string studentIDStr, name, fatherName, dob, classNoStr, monthlyFeeStr, admissionFeeStr;

        // Read all 7 pipe-separated columns
        if (!getline(ss, studentIDStr, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, fatherName, '|') ||
            !getline(ss, dob, '|') ||
            !getline(ss, classNoStr, '|') ||
            !getline(ss, monthlyFeeStr, '|') ||
            !getline(ss, admissionFeeStr)) {
            continue;
        }

        try {
            Student s;
            s.studentID = stoi(trimText(studentIDStr));
            s.name = trimText(name);
            s.fatherName = trimText(fatherName);
            s.dob = trimText(dob);
            s.classNo = stoi(trimText(classNoStr));
            s.monthlyFee = stod(trimText(monthlyFeeStr));
            s.admissionFee = stod(trimText(admissionFeeStr));
            students.push_back(s);
        } catch (...) {
            // Skip malformed lines safely
            continue;
        }
    }

    return students;
}

bool saveStudents(const vector<Student>& students) {
    ofstream outFile(STUDENTS_FILE);
    if (!outFile.is_open()) {
        return false;
    }

    for (size_t i = 0; i < students.size(); ++i) {
        const Student& s = students[i];
        outFile << s.studentID << "|"
                << cleanField(s.name) << "|"
                << cleanField(s.fatherName) << "|"
                << cleanField(s.dob) << "|"
                << s.classNo << "|"
                << s.monthlyFee << "|"
                << s.admissionFee << "\n";
    }

    return outFile.good();
}

// Common reader for fees.txt and vouchers.txt (same FeeRecord format).
static vector<FeeRecord> loadFeeRecordsFromFile(const string& fileName) {
    vector<FeeRecord> records;
    ifstream inFile(fileName);

    if (!inFile.is_open()) {
        return records;
    }

    string line;
    while (getline(inFile, line)) {
        line = trimText(line);
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string voucherIDStr, studentIDStr, monthStr, yearStr, monthlyFeeStr;
        string previousDueStr, discountStr, fineStr, paidAmountStr, remainingBalanceStr, status;

        // Read all 11 pipe-separated columns
        if (!getline(ss, voucherIDStr, '|') ||
            !getline(ss, studentIDStr, '|') ||
            !getline(ss, monthStr, '|') ||
            !getline(ss, yearStr, '|') ||
            !getline(ss, monthlyFeeStr, '|') ||
            !getline(ss, previousDueStr, '|') ||
            !getline(ss, discountStr, '|') ||
            !getline(ss, fineStr, '|') ||
            !getline(ss, paidAmountStr, '|') ||
            !getline(ss, remainingBalanceStr, '|') ||
            !getline(ss, status)) {
            continue;
        }

        try {
            FeeRecord r;
            r.voucherID = stoi(trimText(voucherIDStr));
            r.studentID = stoi(trimText(studentIDStr));
            r.month = stoi(trimText(monthStr));
            r.year = stoi(trimText(yearStr));
            r.monthlyFee = stod(trimText(monthlyFeeStr));
            r.previousDue = stod(trimText(previousDueStr));
            r.discount = stod(trimText(discountStr));
            r.fine = stod(trimText(fineStr));
            r.paidAmount = stod(trimText(paidAmountStr));
            r.remainingBalance = stod(trimText(remainingBalanceStr));
            r.status = trimText(status);
            records.push_back(r);
        } catch (...) {
            // Skip malformed lines safely
            continue;
        }
    }

    return records;
}

// Common writer for fees.txt and vouchers.txt (same FeeRecord format).
static bool saveFeeRecordsToFile(const string& fileName, const vector<FeeRecord>& records) {
    ofstream outFile(fileName);
    if (!outFile.is_open()) {
        return false;
    }

    for (size_t i = 0; i < records.size(); ++i) {
        const FeeRecord& r = records[i];
        outFile << r.voucherID << "|"
                << r.studentID << "|"
                << r.month << "|"
                << r.year << "|"
                << r.monthlyFee << "|"
                << r.previousDue << "|"
                << r.discount << "|"
                << r.fine << "|"
                << r.paidAmount << "|"
                << r.remainingBalance << "|"
                << cleanField(r.status) << "\n";
    }

    return outFile.good();
}

vector<FeeRecord> loadFeeRecords() {
    return loadFeeRecordsFromFile(FEES_FILE);
}

bool saveFeeRecords(const vector<FeeRecord>& records) {
    return saveFeeRecordsToFile(FEES_FILE, records);
}

vector<FeeRecord> loadVouchers() {
    return loadFeeRecordsFromFile(VOUCHERS_FILE);
}

bool saveVouchers(const vector<FeeRecord>& vouchers) {
    return saveFeeRecordsToFile(VOUCHERS_FILE, vouchers);
}

vector<string> loadClasses() {
    vector<string> classes;
    ifstream inFile(CLASSES_FILE);

    if (!inFile.is_open()) {
        return classes;
    }

    string line;
    while (getline(inFile, line)) {
        line = trimText(line);
        if (!line.empty()) {
            classes.push_back(line);
        }
    }

    return classes;
}

bool saveClasses(const vector<string>& classes) {
    ofstream outFile(CLASSES_FILE);
    if (!outFile.is_open()) {
        return false;
    }

    for (size_t i = 0; i < classes.size(); ++i) {
        string className = trimText(cleanField(classes[i]));
        if (!className.empty()) {
            outFile << className << "\n";
        }
    }

    return outFile.good();
}

int findStudentIndexById(const vector<Student>& students, int studentID) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].studentID == studentID) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int getNextStudentId(const vector<Student>& students) {
    int maxId = 1000;
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].studentID > maxId) {
            maxId = students[i].studentID;
        }
    }
    return maxId + 1;
}

int getNextVoucherID(const vector<FeeRecord>& records) {
    int maxVoucherID = 5000;
    for (size_t i = 0; i < records.size(); ++i) {
        if (records[i].voucherID > maxVoucherID) {
            maxVoucherID = records[i].voucherID;
        }
    }
    return maxVoucherID + 1;
}
