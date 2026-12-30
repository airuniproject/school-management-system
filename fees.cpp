#include "fees.h"

#include <iostream>
#include <limits>
using namespace std;

// Clears invalid input state and discards the rest of the current line
// so typing letters instead of a number never crashes or loops forever.
static void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Internal helper to print a fee voucher in the exact required layout.
// Uses plain cout formatting so whole numbers print cleanly (e.g., 5000, not 5000.00).
static void printVoucher(const FeeRecord& r, const string& studentName) {
    cout << "\n========== FEE VOUCHER ==========\n";
    cout << "Voucher ID       : " << r.voucherID << "\n";
    cout << "Student ID       : " << r.studentID << "\n";
    cout << "Student Name     : " << studentName << "\n";
    cout << "Month / Year     : " << r.month << " / " << r.year << "\n";
    cout << "Monthly Fee      : " << r.monthlyFee << "\n";
    cout << "Previous Due     : " << r.previousDue << "\n";
    cout << "Fine             : " << r.fine << "\n";
    cout << "Discount         : " << r.discount << "\n";
    cout << "Paid Amount      : " << r.paidAmount << "\n";
    cout << "Remaining Balance: " << r.remainingBalance << "\n";
    cout << "Status           : " << r.status << "\n";
    cout << "=================================\n";
}

// Displays the Fee Management menu and keeps looping until the user selects 0 (Back).
void feeMenu() {
    int choice = -1;

    do {
        cout << "\n===== Fee Management =====\n";
        cout << "1. Submit Fee\n";
        cout << "2. Check Fee Status\n";
        cout << "3. Check Previous Dues\n";
        cout << "4. Generate Voucher\n";
        cout << "5. View Voucher\n";
        cout << "6. Check Voucher Status\n";
        cout << "0. Back\n";
        cout << "Enter your choice: ";

        // Guard against non-numeric input (e.g., letters)
        if (!(cin >> choice)) {
            clearBadInput();
            cout << "Invalid choice. Please try again.\n";
            choice = -1;
            continue;
        }

        if (choice == 1) {
            submitFee();
        } else if (choice == 2) {
            checkFeeStatus();
        } else if (choice == 3) {
            checkPreviousDues();
        } else if (choice == 4) {
            generateVoucher();
        } else if (choice == 5) {
            viewVoucher();
        } else if (choice == 6) {
            checkVoucherStatus();
        } else if (choice == 0) {
            cout << "Returning to main menu.\n";
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);
}

// Helper: asks the user for the late fine amount.
// Returns -1 if input is negative or non-numeric so the caller can stop cleanly.
double calculateLateFine() {
    double fine = 0;
    cout << "Enter late fine (0 or more): ";
    if (!(cin >> fine)) {
        clearBadInput();
        return -1;
    }
    if (fine < 0) {
        return -1;
    }
    return fine;
}

// Helper: subtracts discount from the total fee amount.
double applyDiscount(double total, double discount) {
    return total - discount;
}

// Records a fee payment, validates all inputs, calculates balance/status,
// saves to both fees.txt and vouchers.txt, and prints the voucher.
void submitFee() {
    int studentID = 0;
    cout << "Enter Student ID: ";
    if (!(cin >> studentID)) {
        clearBadInput();
        cout << "Invalid Student ID. Nothing saved.\n";
        return;
    }

    // Load students and check that this student exists before doing anything else.
    vector<Student> students = loadStudents();
    if (students.empty()) {
        cout << "No student data yet. Student not found.\n";
        return;
    }

    int index = findStudentIndexById(students, studentID);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    // Load existing fee records and assign the next unique voucher ID (first is 5001).
    vector<FeeRecord> records = loadFeeRecords();
    FeeRecord r;
    r.voucherID = getNextVoucherID(records);
    r.studentID = studentID;

    // Input and validate month (1 to 12) and year (2000 to 2100).
    cout << "Enter Month (1-12): ";
    if (!(cin >> r.month)) {
        clearBadInput();
        cout << "Invalid month. Please enter a number from 1 to 12. Nothing saved.\n";
        return;
    }
    if (r.month < 1 || r.month > 12) {
        cout << "Invalid month. Please enter a number from 1 to 12. Nothing saved.\n";
        return;
    }

    cout << "Enter Year (2000-2100): ";
    if (!(cin >> r.year)) {
        clearBadInput();
        cout << "Invalid year. Nothing saved.\n";
        return;
    }
    if (r.year < 2000 || r.year > 2100) {
        cout << "Invalid year. Please enter a year between 2000 and 2100. Nothing saved.\n";
        return;
    }

    // Copy monthly fee from the Student record (never ask the user to type it).
    r.monthlyFee = students[index].monthlyFee;

    // Input previous due, discount, late fine, and paid amount.
    cout << "Enter previous due (0 or more): ";
    if (!(cin >> r.previousDue)) {
        clearBadInput();
        cout << "Invalid previous due amount. Nothing saved.\n";
        return;
    }
    if (r.previousDue < 0) {
        cout << "Previous due cannot be negative. Nothing saved.\n";
        return;
    }

    cout << "Enter discount (0 or more): ";
    if (!(cin >> r.discount)) {
        clearBadInput();
        cout << "Invalid discount amount. Nothing saved.\n";
        return;
    }
    if (r.discount < 0) {
        cout << "Discount cannot be negative. Nothing saved.\n";
        return;
    }

    r.fine = calculateLateFine();
    if (r.fine < 0) {
        cout << "Invalid fine amount. Fine cannot be negative. Nothing saved.\n";
        return;
    }

    // Discount must not exceed the total amount (monthlyFee + previousDue + fine).
    double total = r.monthlyFee + r.previousDue + r.fine;
    if (r.discount > total) {
        cout << "Error: Discount cannot be more than total payable (" << total << "). Nothing saved.\n";
        return;
    }

    cout << "Enter paid amount (0 or more): ";
    if (!(cin >> r.paidAmount)) {
        clearBadInput();
        cout << "Invalid paid amount. Nothing saved.\n";
        return;
    }
    if (r.paidAmount < 0) {
        cout << "Paid amount cannot be negative. Nothing saved.\n";
        return;
    }

    // Exact balance formula and status rules.
    double payable = applyDiscount(total, r.discount);
    r.remainingBalance = payable - r.paidAmount;

    if (r.remainingBalance <= 0) {
        r.remainingBalance = 0;
        r.status = "Paid";
    } else if (r.paidAmount == 0) {
        r.status = "Unpaid";
    } else {
        r.status = "Partial";
    }

    // Save to BOTH fees.txt and vouchers.txt using Zain's storage functions.
    records.push_back(r);
    bool feesSaved = saveFeeRecords(records);
    bool vouchersSaved = saveVouchers(records);

    if (!feesSaved || !vouchersSaved) {
        cout << "Error: Could not save fee/voucher record to file.\n";
        return;
    }

    printVoucher(r, students[index].name);
}

// --- Stage 3-4 placeholders (will be implemented in Stages 3-4) ---

void checkFeeStatus() {
    cout << "[Stage 3] Check Fee Status is not implemented yet.\n";
}

void checkPreviousDues() {
    cout << "[Stage 3] Check Previous Dues is not implemented yet.\n";
}

void generateVoucher() {
    cout << "[Stage 4] Generate Voucher is not implemented yet.\n";
}

void viewVoucher() {
    cout << "[Stage 4] View Voucher is not implemented yet.\n";
}

void checkVoucherStatus() {
    cout << "[Stage 4] Check Voucher Status is not implemented yet.\n";
}
