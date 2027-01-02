#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "mongoose.h"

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
                  transactions[count].date) == 5) {
        count++;
    }

    fclose(file);

    return count;
}
void calculateTotals(struct Transaction transactions[], int count,
                     float *totalIncome, float *totalExpenses) {

    *totalIncome = 0;
    *totalExpenses = 0;

    for (int i = 0; i < count; i++) {

        if (strcmp(transactions[i].type, "Income") == 0) {
            *totalIncome += transactions[i].amount;
        }

        else if (strcmp(transactions[i].type, "Expense") == 0) {
            *totalExpenses += transactions[i].amount;
        }
    }
}
void escapeHTML(char *input, char *output, int size) {

    int j = 0;

    for (int i = 0; input[i] != '\0' && j < size - 7; i++) {

        if (input[i] == '&') {
            strcpy(output + j, "&amp;");
            j += 5;
        }
        else if (input[i] == '<') {
            strcpy(output + j, "&lt;");
            j += 4;
        }
        else if (input[i] == '>') {
            strcpy(output + j, "&gt;");
            j += 4;
        }
        else if (input[i] == '"') {
            strcpy(output + j, "&quot;");
            j += 6;
        }
        else if (input[i] == '\'') {
            strcpy(output + j, "&#39;");
            j += 5;
        }
        else {
            output[j++] = input[i];
        }
    }

    output[j] = '\0';
}
void saveTransactions(struct Transaction transactions[], int count) {

    FILE *file = fopen("data/transactions.txt", "w");

    if (file == NULL) {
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
int containsText(char *text, char *search) {

    for (int i = 0; text[i] != '\0'; i++) {

        int j = 0;

        while (search[j] != '\0' &&
               tolower(text[i + j]) == tolower(search[j])) {
            j++;
        }

        if (search[j] == '\0') {
            return 1;
        }
    }

    return 0;
}
void saveBudget(float budget) {

    FILE *file = fopen("data/budget.txt", "w");

    if (file == NULL) {
        printf("Error saving budget!\n");
        return;
    }

    fprintf(file, "%.2f", budget);

    fclose(file);
}


float loadBudget() {

    FILE *file = fopen("data/budget.txt", "r");

    if (file == NULL) {
        return 0;
    }

    float budget = 0;

    fscanf(file, "%f", &budget);

    fclose(file);

    return budget;
}
int calculateCategoryTotals(
    struct Transaction transactions[],
    int count,
    struct CategoryTotal categories[]) {

    int categoryCount = 0;

    for (int i = 0; i < count; i++) {

        if (strcmp(transactions[i].type, "Expense") == 0) {

            int found = 0;

            for (int j = 0; j < categoryCount; j++) {

                if (strcmp(categories[j].category,
                           transactions[i].category) == 0) {

                    categories[j].total += transactions[i].amount;
                    found = 1;
                    break;
                }
            }

            if (found == 0) {

                strcpy(categories[categoryCount].category,
                       transactions[i].category);

                categories[categoryCount].total =
                    transactions[i].amount;

                categoryCount++;
            }
        }
    }

    return categoryCount;
}
void showDashboard(struct mg_connection *c) {

    struct Transaction transactions[100];
     int count = loadTransactions(transactions);
struct CategoryTotal categories[100];

int categoryCount = calculateCategoryTotals(
    transactions, count, categories);
    float totalIncome, totalExpenses;

    calculateTotals(transactions, count,
                    &totalIncome, &totalExpenses);

    float balance = totalIncome - totalExpenses;
    float monthlyBudget = loadBudget();
float budgetRemaining = monthlyBudget - totalExpenses;
float budgetPercentage = 0;

if (monthlyBudget > 0) {
    budgetPercentage = (totalExpenses / monthlyBudget) * 100;
}
char budgetAlert[100];

if (monthlyBudget <= 0) {
    strcpy(budgetAlert, "Set a budget to see alerts.");
}
else if (budgetPercentage < 50) {
    strcpy(budgetAlert, "SAFE: Your spending is under control!");
}
else if (budgetPercentage <= 80) {
    strcpy(budgetAlert, "WARNING: You have used a significant part of your budget.");
}
else if (budgetPercentage <= 100) {
    strcpy(budgetAlert, "DANGER: You are close to your budget limit!");
}
else {
    strcpy(budgetAlert, "BUDGET EXCEEDED! You have spent more than your budget.");
}
    char page[30000];

    snprintf(page, sizeof(page),
        "<head>"
"<title>Personal Finance Tracker</title>"
"<style>"

"body {"
"background: linear-gradient(135deg, #0f172a, #172554, #111827);"
"color: #e2e8f0;"
"font-family: Arial, sans-serif;"
"margin: 0;"
"padding: 35px;"
"min-height: 100vh;"
"}"

"h1 {"
"color: #38bdf8;"
"text-align: center;"
"font-size: 36px;"
"font-weight: bold;"
"letter-spacing: 1px;"
"margin-bottom: 40px;"
"text-shadow: 0 0 15px rgba(56,189,248,0.25);"
"}"

"h2 {"
"color: #7dd3fc;"
"margin-top: 30px;"
"margin-bottom: 18px;"
"font-size: 21px;"
"font-weight: 600;"
"padding-bottom: 10px;"
"border-bottom: 1px solid #334155;"
"}"

"th {"
"background: linear-gradient(90deg, #1d4ed8, #2563eb);"
"color: white;"
"padding: 16px;"
"text-align: left;"
"font-size: 14px;"
"letter-spacing: 0.5px;"
"}"

"td {"
"padding: 15px;"
"border-bottom: 1px solid #334155;"
"font-size: 14px;"
"}"

"tr:hover {"
"background-color: #293548;"
"}"

"input, select {"
"background-color: #0f172a;"
"color: #f8fafc;"
"border: 1px solid #475569;"
"padding: 13px;"
"border-radius: 8px;"
"margin: 8px;"
"outline: none;"
"font-size: 14px;"
"transition: border-color 0.3s, box-shadow 0.3s;"
"}"

"input:focus, select:focus {"
"border-color: #38bdf8;"
"box-shadow: 0 0 8px rgba(56,189,248,0.25);"
"}"

"form {"
"background-color: rgba(30, 41, 59, 0.75);"
"padding: 20px;"
"border-radius: 12px;"
"margin-bottom: 25px;"
"border: 1px solid #334155;"
"}"

"input:focus, select:focus {"
"border-color: #38bdf8;"
"}"

"input::placeholder {"
"color: #94a3b8;"
"}"
".summary-container {"
"display: flex;"
"gap: 20px;"
"margin: 30px 0;"
"}"

".card {"
"flex: 1;"
"background: linear-gradient(145deg, #1e293b, #273449);"
"padding: 28px;"
"border-radius: 15px;"
"text-align: center;"
"border: 1px solid #334155;"
"box-shadow: 0 8px 20px rgba(0,0,0,0.25);"
"transition: transform 0.3s, box-shadow 0.3s;"
"}"

".card:hover {"
"transform: translateY(-6px);"
"box-shadow: 0 12px 25px rgba(56,189,248,0.15);"
"}"

".card h3 {"
"color: #94a3b8;"
"font-size: 16px;"
"}"

".card h2 {"
"font-size: 25px;"
"margin-bottom: 5px;"
"}"

".income-card h2 {"
"color: #22c55e;"
"}"

".expense-card h2 {"
"color: #ef4444;"
"}"

".balance-card h2 {"
"color: #38bdf8;"
"}"

"button {"
"background: linear-gradient(135deg, #2563eb, #0ea5e9);"
"color: white;"
"border: none;"
"padding: 12px 20px;"
"border-radius: 8px;"
"cursor: pointer;"
"font-weight: bold;"
"font-size: 14px;"
"transition: all 0.3s ease;"
"box-shadow: 0 4px 12px rgba(37,99,235,0.25);"
"}"

"button:hover {"
"background: linear-gradient(135deg, #1d4ed8, #0284c7);"
"transform: translateY(-2px);"
"box-shadow: 0 6px 15px rgba(37,99,235,0.4);"
"}"

"table {"
"width: 100%;"
"border-collapse: separate;"
"border-spacing: 0;"
"background-color: #1e293b;"
"border-radius: 12px;"
"overflow: hidden;"
"margin-top: 20px;"
"box-shadow: 0 8px 20px rgba(0,0,0,0.2);"
"}"

"</style>"
"</head>"

        "<body>"

        "<h1>Personal Finance Tracker</h1>"

       "<div class='summary-container'>"

"<div class='card income-card'>"
"<h3>Total Income</h3>"
"<h2>Rs. %.2f</h2>"
"</div>"

"<div class='card expense-card'>"
"<h3>Total Expenses</h3>"
"<h2>Rs. %.2f</h2>"
"</div>"

"<div class='card balance-card'>"
"<h3>Remaining Balance</h3>"
"<h2>Rs. %.2f</h2>"
"</div>"

"</div>"
        "<h2>Monthly Budget: Rs. %.2f</h2>"
"<h2>Budget Remaining: Rs. %.2f</h2>"
"<h2>Budget Alert: %s</h2>"
"<h2>Budget Used: %.2f%%</h2>"

        "<h2>Monthly Budget</h2>"
"<form method='POST' action='/budget'>"
"<input type='number' name='budget' placeholder='Enter monthly budget' min='0.01' step='0.01' required>"
"<button type='submit'>Set Budget</button>"
"</form>"

        "<h2>Add Transaction</h2>"

        "<form method='POST' action='/add'>"

        "<select name='type' required>"
        "<option value='Income'>Income</option>"
        "<option value='Expense'>Expense</option>"
        "</select>"

        "<input type='text' name='description' placeholder='Description' required>"

        "<input type='text' name='category' placeholder='Category' required>"

        "<input type='number' name='amount' placeholder='Amount' min='0.01' step='0.01' required>"

        "<button type='submit'>Add Transaction</button>"

        "</form>"

        "<h2>Search Transactions</h2>"
"<form method='GET' action='/search'>"
"<input type='text' name='q' placeholder='Search description or category' required>"
"<button type='submit'>Search</button>"
"</form>"
"<h2>Transaction History</h2>"

        "<table border='1'>"

        "<tr>"
        "<th>Type</th>"
        "<th>Description</th>"
        "<th>Category</th>"
        "<th>Amount</th>"
        "<th>Date</th>"
        "<th>Action</th>"
        "</tr>",

        totalIncome, totalExpenses, balance,
                        monthlyBudget, budgetRemaining,
                              budgetAlert, budgetPercentage
                          
    );

        int used = strlen(page);

    for (int i = 0; i < count; i++) {

        char safeDescription[300];
        char safeCategory[180];

        escapeHTML(transactions[i].description,
                   safeDescription, sizeof(safeDescription));

        escapeHTML(transactions[i].category,
                   safeCategory, sizeof(safeCategory));

        int written = snprintf(page + used, sizeof(page) - used,

            "<tr>"
            "<td>%s</td>"
            "<td>%s</td>"
            "<td>%s</td>"
            "<td>Rs. %.2f</td>"
"<td>%s</td>"
"<td>"
"<form method='POST' action='/delete'>"
"<input type='hidden' name='index' value='%d'>"
"<button type='submit'>Delete</button>"
"</form>"
"</td>"
"</tr>",

            transactions[i].type,
            safeDescription,
            safeCategory,
            transactions[i].amount,
            transactions[i].date,
            i
        );

        if (written < 0 || written >= (int)(sizeof(page) - used)) {
            break;
        }

        used += written;
    }

    used += snprintf(page + used, sizeof(page) - used,
    "</table>"
    "<h2>Monthly Expense Analytics</h2>"
    "<table border='1'>"
    "<tr><th>Category</th><th>Total Expenses</th></tr>");

for (int i = 0; i < categoryCount; i++) {

    char safeCategory[180];

    escapeHTML(categories[i].category,
               safeCategory, sizeof(safeCategory));

    int written = snprintf(page + used, sizeof(page) - used,
        "<tr><td>%s</td><td>Rs. %.2f</td></tr>",
        safeCategory,
        categories[i].total);

    if (written < 0 || written >= (int)(sizeof(page) - used)) {
        break;
    }

    used += written;
}

mg_http_reply(c, 200, "Content-Type: text/html\r\n",
              "%s</body></html>", page);
    }
void getCurrentDate(char date[]) {

    time_t now = time(NULL);
    struct tm *current = localtime(&now);

    strftime(date, 11, "%d-%m-%Y", current);
}

void eventHandler(struct mg_connection *c, int ev, void *ev_data) {

    if (ev != MG_EV_HTTP_MSG) {
        return;
    }

    struct mg_http_message *hm = ev_data;

    // ADD TRANSACTION
    if (mg_match(hm->uri, mg_str("/add"), NULL) &&
        mg_strcmp(hm->method, mg_str("POST")) == 0) {

        char type[10];
        char description[50];
        char category[30];
        char amountText[30];

        if (mg_http_get_var(&hm->body, "type",
                            type, sizeof(type)) < 0 ||
            mg_http_get_var(&hm->body, "description",
                            description, sizeof(description)) < 0 ||
            mg_http_get_var(&hm->body, "category",
                            category, sizeof(category)) < 0 ||
            mg_http_get_var(&hm->body, "amount",
                            amountText, sizeof(amountText)) < 0) {

            mg_http_reply(c, 400, "", "Invalid form data");
            return;
        }

        if (strcmp(type, "Income") != 0 &&
            strcmp(type, "Expense") != 0) {

            mg_http_reply(c, 400, "", "Invalid transaction type");
            return;
        }

        if (strchr(description, '|') != NULL ||
            strchr(description, '\n') != NULL ||
            strchr(category, '|') != NULL ||
            strchr(category, '\n') != NULL ||
            description[0] == '\0' ||
            category[0] == '\0') {

            mg_http_reply(c, 400, "", "Invalid description or category");
            return;
        }

        char *end;
        float amount = strtof(amountText, &end);

        if (end == amountText || *end != '\0' ||
            amount <= 0 || amount > 1000000000.0f) {

            mg_http_reply(c, 400, "", "Invalid amount");
            return;
        }

        struct Transaction transactions[100];

        int count = loadTransactions(transactions);

        if (count >= 100) {
            mg_http_reply(c, 400, "", "Transaction limit reached");
            return;
        }

        strcpy(transactions[count].type, type);
        strcpy(transactions[count].description, description);
        strcpy(transactions[count].category, category);

        transactions[count].amount = amount;

        getCurrentDate(transactions[count].date);

        count++;

        saveTransactions(transactions, count);

        mg_http_reply(c, 303, "Location: /\r\n", "");
        return;
    }

    // DELETE TRANSACTION
    if (mg_match(hm->uri, mg_str("/delete"), NULL) &&
        mg_strcmp(hm->method, mg_str("POST")) == 0) {

        char indexText[20];

        if (mg_http_get_var(&hm->body, "index",
                            indexText, sizeof(indexText)) < 0) {

            mg_http_reply(c, 400, "", "Invalid transaction index");
            return;
        }

        char *end;
        long index = strtol(indexText, &end, 10);

        if (end == indexText || *end != '\0' ||
            index < 0 || index >= 100) {

            mg_http_reply(c, 400, "", "Invalid transaction index");
            return;
        }

        struct Transaction transactions[100];

        int count = loadTransactions(transactions);

        if (index >= count) {
            mg_http_reply(c, 400, "", "Transaction not found");
            return;
        }

        for (int i = (int)index; i < count - 1; i++) {
            transactions[i] = transactions[i + 1];
        }

        count--;

        saveTransactions(transactions, count);

        mg_http_reply(c, 303, "Location: /\r\n", "");
        return;
    }
    
    // SEARCH TRANSACTIONS
if (mg_match(hm->uri, mg_str("/search"), NULL) &&
    mg_strcmp(hm->method, mg_str("GET")) == 0) {

    char searchTerm[50];

    if (mg_http_get_var(&hm->query, "q",
                        searchTerm, sizeof(searchTerm)) < 0) {

        mg_http_reply(c, 400, "", "Invalid search");
        return;
    }

    struct Transaction transactions[100];

    int count = loadTransactions(transactions);
   

    char page[30000];

    snprintf(page, sizeof(page),
        "<html><body>"
        "<h1>Search Results</h1>"
        "<form method='GET' action='/search'>"
        "<input type='text' name='q' placeholder='Search again' required>"
        "<button type='submit'>Search</button>"
        "</form>"
        "<table border='1'>"
        "<tr><th>Type</th><th>Description</th>"
        "<th>Category</th><th>Amount</th><th>Date</th></tr>");

    int used = strlen(page);

    for (int i = 0; i < count; i++) {

        if (containsText(transactions[i].description, searchTerm) ||
            containsText(transactions[i].category, searchTerm)) {

            char safeDescription[300];
            char safeCategory[180];

            escapeHTML(transactions[i].description,
                       safeDescription, sizeof(safeDescription));

            escapeHTML(transactions[i].category,
                       safeCategory, sizeof(safeCategory));

            int written = snprintf(page + used, sizeof(page) - used,
                "<tr><td>%s</td><td>%s</td>"
                "<td>%s</td><td>Rs. %.2f</td><td>%s</td></tr>",
                transactions[i].type,
                safeDescription,
                safeCategory,
                transactions[i].amount,
                transactions[i].date);

            if (written < 0 || written >= (int)(sizeof(page) - used))
                break;

            used += written;
        }
    }

   mg_http_reply(c, 200,
              "Content-Type: text/html\r\n",
              "%s</table></body></html>", page);

    return;
}
// SET MONTHLY BUDGET
if (mg_match(hm->uri, mg_str("/budget"), NULL) &&
    mg_strcmp(hm->method, mg_str("POST")) == 0) {

    char budgetText[30];

    if (mg_http_get_var(&hm->body, "budget",
                        budgetText, sizeof(budgetText)) < 0) {

        mg_http_reply(c, 400, "", "Invalid budget");
        return;
    }

    char *end;
    float budget = strtof(budgetText, &end);

    if (end == budgetText || *end != '\0' ||
        budget <= 0 || budget > 1000000000.0f) {

        mg_http_reply(c, 400, "", "Invalid budget amount");
        return;
    }

    saveBudget(budget);

    mg_http_reply(c, 303, "Location: /\r\n", "");
    return;
}
    // DISPLAY DASHBOARD
    if (mg_match(hm->uri, mg_str("/"), NULL) &&
        mg_strcmp(hm->method, mg_str("GET")) == 0) {

        showDashboard(c);
        return;
    }

    // SERVE OTHER WEB FILES
    struct mg_http_serve_opts opts = {0};

    opts.root_dir = "web";

    mg_http_serve_dir(c, hm, &opts);
}

int main(void) {

    struct mg_mgr mgr;

    mg_mgr_init(&mgr);

    mg_http_listen(&mgr, "http://127.0.0.1:8000",
                   eventHandler, NULL);

    printf("Finance Tracker server running!\n");
    printf("Open http://127.0.0.1:8000/index.html\n");

    while (1) {
        mg_mgr_poll(&mgr, 1000);
    }

    mg_mgr_free(&mgr);

    return 0;
}