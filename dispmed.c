#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

Node* root = NULL;

// Print table rows from BST
void displayTableRows(Node* root) {
    if (root == NULL) return;

    displayTableRows(root->left);

    printf("<tr>");
    printf("<td>%s</td>", root->data.name);
    printf("<td>%s</td>", root->data.dosage);
    printf("<td>%d</td>", root->data.quantity);
    printf("<td>%.2f</td>", root->data.price);
    printf("<td>%s</td>", root->data.exp_date);
    printf("<td>%s</td>", root->data.availability);
    printf("</tr>");

    displayTableRows(root->right);
}

int main() {
    printf("Content-Type: text/html\n\n");
    printf("<html><head><title>All Medicines</title>");
    printf("<style>");
    printf("body { font-family: Arial; background-color: cadetblue; color: black; text-align: center; }");
    printf(".container { background-color: white; color: black; padding: 20px; margin: 50px auto; width: 80%%; border-radius: 10px; box-shadow: 0 0 10px rgba(0,0,0,0.3); }");
    printf("table { width: 100%%; border-collapse: collapse; }");
    printf("th, td { padding: 12px; border: 1px solid #ddd; }");
    printf("th { background-color: cadetblue; color: white; }");
    printf("tr:nth-child(even) { background-color: #f2f2f2; }");
    printf("a {text-align:center; background-color:cadetblue;color:black;text-decoration:none;margin:10px;border-radius:5px;padding:10px;}");
    printf("a:hover{background-color:green;color:black;}");
    printf("</style>");
    printf("</head><body>");

    printf("<div class='container'>");
    printf("<h1> Medicines</h1>");

    FILE* fp = fopen("medicines.dat", "rb");
    if (fp != NULL) {
        root = loadFromFile(fp);
        fclose(fp);

        if (root == NULL) {
            printf("<p>No medicines available.</p>");
        } else {
            printf("<table>");
            printf("<tr><th>Name</th><th>Dosage</th><th>Quantity</th><th>Price</th><th>Expiry Date</th><th>Availability</th></tr>");
            displayTableRows(root);
            printf("</table>");
        }
    } else {
        printf("<p>Medicine database not found.</p>");
    }

    printf("<br><br><a href='/medicine.html'>Add More Medicines</a>");
    printf("<a href='Medicinedash.html'>Back</a>");
    printf("</div></body></html>");
    return 0;
}

