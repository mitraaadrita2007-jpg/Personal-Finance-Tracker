#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
struct Transaction {
    char type[10];
    char description[50];
    char category[30];
    char date[11];
    float amount;
};
struct CategoryTotal {
    char category[50];
    float total;
};
void saveTransactions(struct Transaction transactions[], int count) {

    FILE *file = fopen("data/transactions.txt", "w");

    if (file == NULL) {
        printf("\nError saving transactions!\n");
        return;
    }

    for (int i = 0; i < count; i++) {

        fprintf(file, "%s|%s|%s|%.2f|%s\n",
        transactions[i].type,
        transactions[i].description,
        transactions[i].category,
        transactions[i].amount,
        transactions[i].date);
    }

    fclose(file);
}
int loadTransactions(struct Transaction transactions[]) {

    FILE *file = fopen("data/transactions.txt", "r");

    if (file == NULL) {
        return 0;
    }

    int count = 0;

    while (count < 100 &&
          fscanf(file, " %9[^|]|%49[^|]|%29[^|]|%f|%10[^\n]\n",
       transactions[count].type,
       transactions[count].description,
       transactions[count].category,
       &transactions[count].amount,
       transactions[count].date)==5){
    count++;
    }

    fclose(file);

    return count;
}
void saveBudget(float monthlyBudget) {
    FILE *file = fopen("data/budget.txt", "w");

    if (file == NULL) {
        printf("\nError saving budget!\n");
        return;
    }

    fprintf(file, "%.2f", monthlyBudget);

    fclose(file);
}
float loadBudget(void) {
    FILE *file = fopen("data/budget.txt", "r");

    if (file == NULL) {
        return 0;
    }

    float budget = 0;

    if (fscanf(file, "%f", &budget) != 1) {
        budget = 0;
    }

    fclose(file);

    return budget;
}
void clearInputBuffer(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        // Keep clearing characters until the line ends
    }
}
void getCurrentDate(char date[]) {
    time_t currentTime = time(NULL);

    struct tm *localTime = localtime(&currentTime);

    strftime(date, 11, "%d-%m-%Y", localTime);
}

int main() {
    int choice;
    struct Transaction transactions[100];
    int transactionCount = loadTransactions(transactions);
    float monthlyBudget = loadBudget();
    float totalExpenses = 0;
    char searchTerm[50];
    int found = 0;
 for (int i = 0; i < transactionCount; i++) {

     if (strcmp(transactions[i].type, "Expense") == 0) {
        totalExpenses += transactions[i].amount;
    }
  
}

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
        printf("7. search Transactions Category-wise\n");
        printf("8. Monthly Transaction Report\n");
        printf("9. Exit\n");

       printf("\nEnter your choice: ");

      if (scanf("%d", &choice) != 1) {
      printf("\nInvalid input! Please enter a number from 1 to 7.\n");

      while (getchar() != '\n');

      continue;
   }

        switch (choice) {

            case 1:
                if (transactionCount < 100) {

                 printf("\nEnter income source: ");

                clearInputBuffer();

fgets(transactions[transactionCount].description, 50, stdin);

transactions[transactionCount].description[
    strcspn(transactions[transactionCount].description, "\n")
] = '\0';
if (strlen(transactions[transactionCount].description) == 0) {
    printf("\nIncome source cannot be empty!\n");
    break;
}
 printf("Enter income category: ");

fgets(transactions[transactionCount].category, 30, stdin);

transactions[transactionCount].category[
    strcspn(transactions[transactionCount].category, "\n")
] = '\0';

if (strlen(transactions[transactionCount].category) == 0) {
    printf("\nIncome category cannot be empty!\n");
    break;
}

                 printf("Enter income amount: ");
                 if (scanf("%f", &transactions[transactionCount].amount) != 1) {
                 printf("\nInvalid input! Please enter a numeric amount.\n");
                 while (getchar() != '\n');

                 break;
                }

                 if (transactions[transactionCount].amount <= 0) {
                 printf("\nInvalid amount! Income must be greater than zero.\n");
                 break;
                }
                snprintf(transactions[transactionCount].type, 10, "Income");
                getCurrentDate(transactions[transactionCount].date);
                transactionCount++;

                saveTransactions(transactions, transactionCount);

                printf("\nIncome Added Successfully!\n");

                } else {
                   printf("Transaction limit reached!\n");
               }

                break;
            case 2:
               if (transactionCount < 100) {

               printf("\nEnter expense description: ");

clearInputBuffer();

fgets(transactions[transactionCount].description, 50, stdin);

transactions[transactionCount].description[
    strcspn(transactions[transactionCount].description, "\n")
] = '\0';

if (strlen(transactions[transactionCount].description) == 0) {
    printf("\nExpense description cannot be empty!\n");
    break;
}

            printf("Enter expense category: ");

fgets(transactions[transactionCount].category, 30, stdin);

transactions[transactionCount].category[
    strcspn(transactions[transactionCount].category, "\n")
] = '\0';

if (strlen(transactions[transactionCount].category) == 0) {
    printf("\nExpense category cannot be empty!\n");
    break;
}
                printf("Enter expense amount: ");

            if (scanf("%f", &transactions[transactionCount].amount) != 1) {
             printf("\nInvalid input! Please enter a numeric amount.\n");

             while (getchar() != '\n');

             break;
            }
                if (transactions[transactionCount].amount <= 0) {
                    printf("\nInvalid amount! Expense must be greater than zero.\n");
                     break;
                 }

                snprintf(transactions[transactionCount].type, 10, "Expense");
                getCurrentDate(transactions[transactionCount].date);
                totalExpenses += transactions[transactionCount].amount;
                transactionCount++;
                saveTransactions(transactions, transactionCount);
                printf("\nExpense Added Successfully!\n");

                } else {
                   printf("Transaction limit reached!\n");
                }

                break;
           case 3:
    if (transactionCount == 0) {
        printf("\nNo transactions found!\n");
    } else {
        printf("\n========== TRANSACTION HISTORY ==========\n");

        for (int i = 0; i < transactionCount; i++) {
            printf("\nTransaction %d\n", i + 1);
            printf("Type: %s\n", transactions[i].type);
            printf("Description: %s\n", transactions[i].description);
            printf("Category: %s\n", transactions[i].category);
            printf("Amount: Rs. %.2f\n", transactions[i].amount);
            printf("Date: %s\n", transactions[i].date);
        }
    }
    break;

           case 4:
    printf("\nEnter your monthly budget: Rs. ");
    if (scanf("%f", &monthlyBudget) != 1) {
    printf("\nInvalid input! Please enter a numeric budget.\n");

    while (getchar() != '\n');

    monthlyBudget = loadBudget();

    break;
} 

    if (monthlyBudget > 0) {
        saveBudget(monthlyBudget);

        printf("\nMonthly budget set successfully!\n");
        printf("Your budget: Rs. %.2f\n", monthlyBudget);
    } else {
        printf("\nInvalid budget! Please enter a positive amount.\n");
        monthlyBudget = loadBudget();
    }

    break;
            case 5:
                printf("\n========== FINANCIAL SUMMARY ==========\n");

                 printf("Monthly Budget: Rs. %.2f\n", monthlyBudget);
                 printf("Total Expenses: Rs. %.2f\n", totalExpenses);

                if (monthlyBudget > 0) {
                printf("Remaining Budget: Rs. %.2f\n",
                       monthlyBudget - totalExpenses);

                if (totalExpenses > monthlyBudget) {
                     printf("\nWARNING! You have exceeded your budget!\n");
                } else {
                     printf("\nYou are within your budget!\n");
                }
                } else {
                      printf("\nPlease set your monthly budget first!\n");
                }

                break;

            case 6:
              printf("\nEnter description or category to search: ");
              scanf(" %49[^\n]", searchTerm);

             found = 0;

    for (int i = 0; i < transactionCount; i++) {

        if (strstr(transactions[i].description, searchTerm) != NULL ||
            strstr(transactions[i].category, searchTerm) != NULL) {

            printf("\nTransaction %d\n", i + 1);
            printf("Type: %s\n", transactions[i].type);
            printf("Description: %s\n", transactions[i].description);
            printf("Category: %s\n", transactions[i].category);
            printf("Amount: Rs. %.2f\n", transactions[i].amount);

            found = 1;
        }
    }

    if (found == 0) {
        printf("\nNo matching transactions found!\n");
    }

    break;

   case 7:
    printf("\n========== CATEGORY-WISE EXPENSES ==========\n");

    struct CategoryTotal categories[100];
    int categoryCount = 0;

    for (int i = 0; i < transactionCount; i++) {

        if (strcmp(transactions[i].type, "Expense") == 0) {

            int foundCategory = -1;

            for (int j = 0; j < categoryCount; j++) {

                if (strcmp(categories[j].category, transactions[i].category) == 0) {

                    foundCategory = j;
                    break;
                }
            }

            if (foundCategory != -1) {
                categories[foundCategory].total += transactions[i].amount;
            }
            else {

    strcpy(categories[categoryCount].category,
           transactions[i].category);

    categories[categoryCount].total = transactions[i].amount;

    categoryCount++;
}
        }
    }
    if (categoryCount == 0) {
    printf("\nNo expenses found!\n");
} else {

    for (int i = 0; i < categoryCount; i++) {

        printf("%s: Rs. %.2f\n",
               categories[i].category,
               categories[i].total);
    }
}
    break;

            case 8:
             printf("\n========== MONTHLY TRANSACTION REPORT ==========\n");
             int month, year;
             float totalIncome = 0;
             float monthlyExpenses = 0;
             printf("\nEnter month (1-12): ");

if (scanf("%d", &month) != 1 || month < 1 || month > 12) {
    printf("\nInvalid month! Please enter 1 to 12.\n");
    clearInputBuffer();
    break;
}
        printf("Enter year (YYYY): ");

if (scanf("%d", &year) != 1 || year < 1) {
    printf("\nInvalid year! Please enter a valid year.\n");
    clearInputBuffer();
    break;
}
             for (int i = 0; i < transactionCount; i++) {
                   int day, transactionMonth, transactionYear;
                  if (sscanf(transactions[i].date, "%2d-%2d-%4d",
                            &day, &transactionMonth, &transactionYear) == 3 &&
                            transactionMonth == month &&
                            transactionYear == year) {

    if (strcmp(transactions[i].type, "Income") == 0) {
        totalIncome += transactions[i].amount;
    }

    else if (strcmp(transactions[i].type, "Expense") == 0) {
        monthlyExpenses += transactions[i].amount;
    }

    }
   }
   printf("\n========== REPORT ==========\n");
printf("Month: %d\n", month);
printf("Year: %d\n", year);

printf("Total Income: Rs. %.2f\n", totalIncome);
printf("Total Expenses: Rs. %.2f\n", monthlyExpenses);

printf("Remaining Amount: Rs. %.2f\n",
       totalIncome - monthlyExpenses);
             
break;

            case 9:
                printf("Thank you for using Finance Tracker!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 9);

    return 0;
}