#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"  // Your bst.h which has the medicine structure and loadFromFile()

#define DATA_FILE "medicines.dat"
#define LOW_STOCK_THRESHOLD 5  // You can change the threshold

Node* load_medicines() {
    FILE* file = fopen(DATA_FILE, "rb");
    if (!file) return NULL;
    Node* root = loadFromFile(file);
    fclose(file);
    return root;
}

void printLowStock(Node* root) {
    if (!root) return;

    // In-order traversal (left, root, right)
    printLowStock(root->left);

    if (root->data.quantity <= LOW_STOCK_THRESHOLD) {
        printf("<tr>");
        printf("<td>%s</td>", root->data.name);
        printf("<td>%s</td>", root->data.dosage);
        printf("<td>%d</td>", root->data.quantity);
        printf("<td>%s</td>", root->data.exp_date);
        printf("</tr>");
    }

    printLowStock(root->right);
}

int countLowStock(Node* root) {
    if (!root) return 0;

    int count = 0;
    if (root->data.quantity <= LOW_STOCK_THRESHOLD) {
        count++;
    }
    count += countLowStock(root->left);
    count += countLowStock(root->right);
    return count;
}

int main() {
    printf("Content-Type: text/html\n\n");

    printf("<!DOCTYPE html>");
    printf("<html lang='en'>");
    printf("<head>");
    printf("<meta charset='UTF-8'>");
    printf("<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
    printf("<title>Out of Stock Notification</title>");
    printf("<style>"
           "body{font-family:Arial;background-color:#f0f8ff;margin:0;padding:0;} "
           "header{background-color:#5f9ea0;color:white;padding:20px;text-align:center;} "
           ".container{max-width:800px;margin:20px auto;padding:20px;background:white;border-radius:8px;box-shadow:0 2px 10px rgba(0,0,0,0.1);} "
           ".notification{background-color:#e0ffff;border:1px solid #5f9ea0;padding:15px;border-radius:5px;margin-bottom:20px;} "
           "table{width:100%%;border-collapse:collapse;margin-bottom:20px;} th,td{border:1px solid #5f9ea0;padding:10px;text-align:left;} th{background-color:#5f9ea0;color:white;} "
           ".button{display:inline-block;padding:10px 20px;background-color:#5f9ea0;color:white;text-decoration:none;border-radius:5px;transition:background-color 0.3s;} "
           ".button:hover{background-color:#4682b4;} "
           "footer{text-align:center;margin-top:20px;font-size:0.9em;color:#666;} "
           "</style>");
    printf("</head><body>");

    printf("<header><h1>MOTHER PHARMACY</h1></header>");

    // Loading medicines and checking for low stock
    Node* root = load_medicines();
    int lowStockCount = root ? countLowStock(root) : 0;

    printf("<div class='container'>");
    printf("<div class='notification'><h2>We're Sorry!</h2><p>The following items are currently out of stock or low in stock.</p></div>");

    printf("<h3>Out of Stock Medicines:</h3>");
    printf("<table><thead><tr><th>Medicine Name</th><th>Dosage</th><th>Quantity</th><th>Expiry Date</th></tr></thead><tbody>");
    
    if (root) {
        printLowStock(root);
    } else {
        printf("<tr><td colspan='4' style='text-align:center;'>No medicines available.</td></tr>");
    }

    printf("</tbody></table>");

    printf("<a href='sales.html' class='button'>Buy Other Medicines</a> ");
    printf("<a href='Dashboard1.html' class='button'>Go to Dashboard</a>");

    printf("</div>");

    printf("<footer><p>&copy; 2025 Mother Pharmacy. All rights reserved.</p></footer>");

    printf("</body></html>");

    return 0;
}

