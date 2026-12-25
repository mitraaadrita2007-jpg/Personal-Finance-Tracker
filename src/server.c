#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mongoose.h"

struct Transaction {
    char type[10];
    char description[50];
    char category[30];
    char date[11];
    float amount;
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
void showDashboard(struct mg_connection *c) {

    struct Transaction transactions[100];

    int count = loadTransactions(transactions);

    float totalIncome, totalExpenses;

    calculateTotals(transactions, count,
                    &totalIncome, &totalExpenses);

    float balance = totalIncome - totalExpenses;

    char page[30000];

    snprintf(page, sizeof(page),

        "<!DOCTYPE html>"
        "<html>"
        "<head>"
        "<title>Personal Finance Tracker</title>"
        "</head>"

        "<body>"

        "<h1>Personal Finance Tracker</h1>"

        "<h2>Total Income: Rs. %.2f</h2>"
        "<h2>Total Expenses: Rs. %.2f</h2>"
        "<h2>Remaining Balance: Rs. %.2f</h2>"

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

        totalIncome, totalExpenses, balance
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

    mg_http_reply(c, 200,
                  "Content-Type: text/html\r\n",
                  "%s</table></body></html>",
                  page);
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