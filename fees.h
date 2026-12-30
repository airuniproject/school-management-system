#ifndef FEES_H
#define FEES_H

#include "models.h"
#include "storage.h"

void feeMenu();
void submitFee();
void checkFeeStatus();
void checkPreviousDues();
void generateVoucher();
void viewVoucher();
void checkVoucherStatus();
double calculateLateFine(); // helper
double applyDiscount(double total, double discount);

#endif
