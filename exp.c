// exp.cgi
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bst.h"

#define DATA_FILE "medicines.dat"

// Function to load medicines
Node* load_medicines() {
    FILE* file = fopen(DATA_FILE, "rb");
    if (!file) return NULL;
    Node* root = loadFromFile(file);
    fclose(file);
    return root;
}

// Function to compare expiry date
int isExpired(const char* exp_date) {
    int year, month, day;
    struct tm exp_tm = {0};

    if (sscanf(exp_date, "%d-%d-%d", &year, &month, &day) != 3)
        return 0; // If format is wrong, assume not expired

    exp_tm.tm_mday = day;
    exp_tm.tm_mon = month - 1;
    exp_tm.tm_year = year - 1900;

    time_t exp_time = mktime(&exp_tm);
    time_t now = time(NULL);

    return difftime(exp_time, now) < 0;
}


// Function to print expired medicines
int printExpired(Node* root) {
    if (!root) return 0;
    int count = 0;

    count += printExpired(root->left);

    if (isExpired(root->data.exp_date)) {
        printf("<tr>");
        printf("<td>%s</td>", root->data.name);
        printf("<td>%s</td>", root->data.dosage);
        printf("<td>%d</td>", root->data.quantity);
        printf("<td>%s</td>", root->data.exp_date);
        printf("</tr>");
        count++;
    }

    count += printExpired(root->right);

    return count;
}

int main() {
    printf("Content-Type: text/html\n\n");

    printf("<!DOCTYPE html>");
    printf("<html lang='en'>");
    printf("<head>");
    printf("<meta charset='UTF-8'>");
    printf("<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
    printf("<title>Expired Stock Notification</title>");
    printf("<style>"
           "body{font-family:Arial,sans-serif;background-color:#f0f8ff;color:#333;margin:0;padding:0;}"
           "header{background-color:#5f9ea0;color:white;padding:20px;text-align:center;}"
           ".container{max-width:800px;margin:20px auto;padding:20px;background:white;border-radius:8px;box-shadow:0 2px 10px rgba(0,0,0,0.1);}"
           "h1{color:white;}"
           ".notification{background-color:#e0ffff;border:1px solid #5f9ea0;padding:15px;border-radius:5px;margin-bottom:20px;}"
           "table{width:100%%;border-collapse:collapse;margin-bottom:20px;}"
           "th,td{border:1px solid #5f9ea0;padding:10px;text-align:left;}"
           "th{background-color:#5f9ea0;color:white;}"
           ".button{display:inline-block;padding:10px 20px;background-color:#5f9ea0;color:white;text-decoration:none;border-radius:5px;transition:background-color 0.3s;}"
           ".button:hover{background-color:#4682b4;}"
           "footer{text-align:center;margin-top:20px;font-size:0.9em;color:#666;}"
           "</style>");
    printf("</head><body>");

    printf("<header><h1>MOTHER PHARMACY</h1></header>");

    printf("<div class='container'>");
    printf("<div class='notification'><h2>Expired Stock Notification</h2><p>The following items have expired and are no longer available for sale.</p></div>");
    printf("<h3>Expired Medicines:</h3>");
    printf("<table><thead><tr><th>Medicine Name</th><th>Dosage</th><th>Quantity</th><th>Expiry Date</th></tr></thead><tbody>");

    Node* root = load_medicines();
    int expired_count = 0;
    if (root) {
        expired_count = printExpired(root);
    }

    if (expired_count == 0) {
        printf("<tr><td colspan='4' style='text-align:center;'>No medicines are currently expired.</td></tr>");
    }

    printf("</tbody></table>");
    printf("<a href='searchmed.cgi' class='button'>Browse Similar Products</a>");
    printf("</div>");

    printf("<footer><p>&copy; 2025 Mother Pharmacy. All rights reserved.</p></footer>");

    printf("</body></html>");

    return 0;
}

