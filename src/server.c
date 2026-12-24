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

        mg_http_reply(c, 303,
                      "Location: /index.html\r\n",
                      "");

        return;
    }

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