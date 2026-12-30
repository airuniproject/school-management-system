#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <vector>
#include "models.h"
using namespace std;

// Shared TXT data file names used by all modules
const string STUDENTS_FILE = "students.txt";
const string FEES_FILE = "fees.txt";
const string VOUCHERS_FILE = "vouchers.txt";
const string CLASSES_FILE = "classes.txt";

// Student file operations
vector<Student> loadStudents();
bool saveStudents(const vector<Student>& students);

// FeeRecord file operations
vector<FeeRecord> loadFeeRecords();
bool saveFeeRecords(const vector<FeeRecord>& records);

// Voucher file operations (vouchers use the same FeeRecord structure)
vector<FeeRecord> loadVouchers();
bool saveVouchers(const vector<FeeRecord>& vouchers);

// Class list file operations (for class registration)
vector<string> loadClasses();
bool saveClasses(const vector<string>& classes);

// Shared helper functions so modules do not duplicate common logic
int findStudentIndexById(const vector<Student>& students, int studentID);
int getNextStudentId(const vector<Student>& students);
int getNextVoucherID(const vector<FeeRecord>& records);

#endif
