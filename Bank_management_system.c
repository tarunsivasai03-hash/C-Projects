#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define CYAN    "\x1b[36m"
#define RESET   "\x1b[0m"

void create_account();
void deposit_money();
void withdraw_money();
void check_balance();

const char* ACCOUNT_FILE = "account.dat";

typedef struct {
    char name[50];
    int acc_no;
    float balance;
} Account;

void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int account_exists(int acc_no) {
    FILE *file = fopen(ACCOUNT_FILE, "rb");
    if (!file) return 0;
    Account acc;
    while (fread(&acc, sizeof(acc), 1, file)) {
        if (acc.acc_no == acc_no) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

int main() {
    while (1) {
        int choice;
        printf(CYAN "\n\n*** Bank Management System ***" RESET);
        printf(YELLOW "\n1. Create Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Check Balance");
        printf("\n5. Exit" RESET);
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf(RED "\nInvalid input! Please enter a number.\n" RESET);
            flush_input();
            continue;
        }
        flush_input();

        switch (choice) {
            case 1: create_account(); break;
            case 2: deposit_money(); break;
            case 3: withdraw_money(); break;
            case 4: check_balance(); break;
            case 5:
                printf(GREEN "\nClosing the Bank, Thanks for your visit.\n" RESET);
                return 0;
            default:
                printf(RED "\nInvalid choice!\n" RESET);
        }
    }
}

void create_account() {
    Account acc;
    FILE *file = fopen(ACCOUNT_FILE, "ab+");
    if (!file) {
        printf(RED "\nUnable to open file!!" RESET);
        return;
    }

    printf("\nEnter your name: ");
    if (!fgets(acc.name, sizeof(acc.name), stdin)) {
        printf(RED "Input error." RESET);
        fclose(file);
        return;
    }
    acc.name[strcspn(acc.name, "\n")] = '\0';

    printf("Enter your account number: ");
    if (scanf("%d", &acc.acc_no) != 1) {
        printf(RED "Invalid account number.\n" RESET);
        flush_input();
        fclose(file);
        return;
    }
    flush_input();

    if (account_exists(acc.acc_no)) {
        printf(RED "Account number already exists!\n" RESET);
        fclose(file);
        return;
    }

    acc.balance = 0.0f;
    fwrite(&acc, sizeof(acc), 1, file);
    fclose(file);
    printf(GREEN "\nAccount created successfully!" RESET);
}

void deposit_money() {
    FILE *file = fopen(ACCOUNT_FILE, "rb+");
    if (!file) {
        printf(RED "Unable to open account file!!" RESET);
        return;
    }

    int acc_no;
    float money;
    Account acc_r;
    printf("Enter your account number: ");
    if (scanf("%d", &acc_no) != 1) {
        printf(RED "Invalid account number.\n" RESET);
        flush_input();
        fclose(file);
        return;
    }
    printf("Enter amount to deposit: ");
    if (scanf("%f", &money) != 1 || money <= 0) {
        printf(RED "Invalid amount.\n" RESET);
        flush_input();
        fclose(file);
        return;
    }
    flush_input();

    while (fread(&acc_r, sizeof(acc_r), 1, file)) {
        if (acc_r.acc_no == acc_no) {
            acc_r.balance += money;
            fseek(file, -sizeof(acc_r), SEEK_CUR);
            fwrite(&acc_r, sizeof(acc_r), 1, file);
            fclose(file);
            printf(GREEN "Successfully deposited Rs.%.2f. New balance is Rs.%.2f\n" RESET, money, acc_r.balance);
            return;
        }
    }

    fclose(file);
    printf(RED "Deposit failed: Account no %d not found.\n" RESET, acc_no);
}

void withdraw_money() {
    FILE *file = fopen(ACCOUNT_FILE, "rb+");
    if (!file) {
        printf(RED "\nUnable to open the account file!!!\n" RESET);
        return;
    }

    int acc_no;
    float money;
    Account acc_r;
    printf("Enter your account number: ");
    if (scanf("%d", &acc_no) != 1) {
        printf(RED "Invalid account number.\n" RESET);
        flush_input();
        fclose(file);
        return;
    }
    printf("Enter the amount you wish to withdraw: ");
    if (scanf("%f", &money) != 1 || money <= 0) {
        printf(RED "Invalid amount.\n" RESET);
        flush_input();
        fclose(file);
        return;
    }
    flush_input();

    while (fread(&acc_r, sizeof(acc_r), 1, file)) {
        if (acc_r.acc_no == acc_no) {
            if (acc_r.balance >= money) {
                acc_r.balance -= money;
                fseek(file, -sizeof(acc_r), SEEK_CUR);
                fwrite(&acc_r, sizeof(acc_r), 1, file);
                printf(GREEN "Successfully withdrawn Rs.%.2f. Remaining balance is Rs.%.2f\n" RESET, money, acc_r.balance);
            } else {
                printf(RED "Insufficient balance!\n" RESET);
            }
            fclose(file);
            return;
        }
    }

    fclose(file);
    printf(RED "Withdrawal failed: Account no %d not found.\n" RESET, acc_no);
}

void check_balance() {
    FILE *file = fopen(ACCOUNT_FILE, "rb");
    if (!file) {
        printf(RED "\nUnable to open file!!" RESET);
        return;
    }

    int acc_no;
    Account acc_read;
    printf("Enter your account number: ");
    if (scanf("%d", &acc_no) != 1) {
        printf(RED "Invalid account number.\n" RESET);
        flush_input();
        fclose(file);
        return;
    }
    flush_input();

    while (fread(&acc_read, sizeof(acc_read), 1, file)) {
        if (acc_read.acc_no == acc_no) {
            printf(BLUE "\nAccount Holder: %s" RESET, acc_read.name);
            printf(GREEN "\nYour current balance is Rs.%.2f\n" RESET, acc_read.balance);
            fclose(file);
            return;
        }
    }
    fclose(file);
    printf(RED "\nAccount No:%d was not found.\n" RESET, acc_no);
}
