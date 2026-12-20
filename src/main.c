#include <stdio.h>

struct Transaction {
    char type[10];
    char description[50];
    char category[30];
    float amount;
};

int main() {
    int choice;
    struct Transaction transactions[100];
    int transactionCount = 0;
    char incomeSource[50];
    float incomeAmount;
    char expenseDescription[50];
    char expenseCategory[30];
    float expenseAmount;

    printf("=================================\n");
    printf("   PERSONAL FINANCE TRACKER\n");
    printf("=================================\n");
    printf("Welcome to your Finance Tracker!\n");

    do {

        printf("\n1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. View Transactions\n");
        printf("4. Set Monthly Budget\n");
        printf("5. View Financial Summary\n");
        printf("6. Search Transactions\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                if (transactionCount < 100) {

                 printf("\nEnter income source: ");
                 scanf(" %49[^\n]", transactions[transactionCount].description);

                 printf("Enter income category: ");
                 scanf(" %29[^\n]", transactions[transactionCount].category);

                 printf("Enter income amount: ");
                 scanf("%f", &transactions[transactionCount].amount);

                 snprintf(transactions[transactionCount].type, 10, "Income");

                 transactionCount++;

                 printf("\nIncome Added Successfully!\n");

                } else {
                   printf("Transaction limit reached!\n");
               }

                break;
            case 2:
               if (transactionCount < 100) {

                printf("\nEnter expense description: ");
                scanf(" %49[^\n]", transactions[transactionCount].description);

                printf("Enter expense category: ");
                scanf(" %29[^\n]", transactions[transactionCount].category);

                printf("Enter expense amount: ");
                scanf("%f", &transactions[transactionCount].amount);

                snprintf(transactions[transactionCount].type, 10, "Expense");

                transactionCount++;

                printf("\nExpense Added Successfully!\n");

                } else {
                   printf("Transaction limit reached!\n");
                }

                break;
            case 3:
                printf("View Transactions selected.\n");
                break;

            case 4:
                printf("Set Monthly Budget selected.\n");
                break;

            case 5:
                printf("Financial Summary selected.\n");
                break;

            case 6:
                printf("Search Transactions selected.\n");
                break;

            case 7:
                printf("Thank you for using Finance Tracker!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 7);

    return 0;
}