#ifndef MODELS_H
#define MODELS_H

#include <string>
using namespace std;

// Common Student structure shared across student, fee, storage, and report modules.
// Stored in students.txt as:
// studentID|name|fatherName|dob|classNo|monthlyFee|admissionFee
struct Student {
    int studentID;
    string name;
    string fatherName;
    string dob;          // Date of birth, example: "2015-03-15"
    int classNo;         // Class 1 to 10
    double monthlyFee;
    double admissionFee;
};

// Common FeeRecord structure shared across fee, storage, and report modules.
// Stored in fees.txt and vouchers.txt as:
// voucherID|studentID|month|year|monthlyFee|previousDue|discount|fine|paidAmount|remainingBalance|status
struct FeeRecord {
    int voucherID;
    int studentID;
    int month;           // 1 to 12
    int year;            // Example: 2026
    double monthlyFee;
    double previousDue;
    double discount;
    double fine;         // Late fine
    double paidAmount;
    double remainingBalance; // monthlyFee + previousDue + fine - discount - paidAmount
    string status;       // "Paid", "Unpaid", or "Partial"
};

#endif
