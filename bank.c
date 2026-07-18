#include <stdio.h>
#include <stdlib.h>

struct Account
{
    int accNo;
    char name[50];
    float balance;
};

// Function declarations
void createAccount();
void deposit();
void withdraw();
void balanceEnquiry();

int main()
{
    int choice;

    while (1)
    {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createAccount();
            break;
        case 2:
            deposit();
            break;
        case 3:
            withdraw();
            break;
        case 4:
            balanceEnquiry();
            break;
        case 5:
            printf("Thank you for using the Bank Management System.\n");
            exit(0);
        default:
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}

// Function to create a new account
void createAccount()
{
    struct Account acc;
    FILE *fp;

    fp = fopen("bank.dat", "ab");

    printf("Enter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);

    fclose(fp);

    printf("Account Created Successfully!\n");
}

// Function to deposit money
void deposit()
{
    FILE *fp;
    struct Account acc;
    int accNo, found = 0;
    float amount;

    fp = fopen("bank.dat", "rb+");

    if (fp == NULL)
    {
        printf("No account found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        if (acc.accNo == accNo)
        {
            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            acc.balance += amount;

            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);

            printf("Amount Deposited Successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(fp);
}

// Function to withdraw money
void withdraw()
{
    FILE *fp;
    struct Account acc;
    int accNo, found = 0;
    float amount;

    fp = fopen("bank.dat", "rb+");

    if (fp == NULL)
    {
        printf("No account found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        if (acc.accNo == accNo)
        {
            printf("Enter Withdrawal Amount: ");
            scanf("%f", &amount);

            if (amount <= acc.balance)
            {
                acc.balance -= amount;

                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);

                printf("Withdrawal Successful.\n");
            }
            else
            {
                printf("Insufficient Balance!\n");
            }

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(fp);
}

// Function to check balance
void balanceEnquiry()
{
    FILE *fp;
    struct Account acc;
    int accNo, found = 0;

    fp = fopen("bank.dat", "rb");

    if (fp == NULL)
    {
        printf("No account found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        if (acc.accNo == accNo)
        {
            printf("\nAccount Number : %d\n", acc.accNo);
            printf("Customer Name  : %s\n", acc.name);
            printf("Current Balance: %.2f\n", acc.balance);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(fp);
}