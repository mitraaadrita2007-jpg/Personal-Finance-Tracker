#include <stdio.h>

int main() {

    int choice;
    char incomeSource[50];
    float incomeAmount;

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
                printf("\nEnter income source: ");
                scanf(" %49[^\n]", incomeSource);

                printf("Enter income amount: ");
                scanf("%f", &incomeAmount);

                printf("\nIncome Added Successfully!\n");
                printf("Source: %s\n", incomeSource);
                printf("Amount: Rs. %.2f\n", incomeAmount);
                break;

            case 2:
                printf("Add Expense selected.\n");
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