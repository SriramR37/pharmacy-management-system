#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bst.h"

#define DATA_FILE "medicines.dat"
#define INVOICE_HTML_FILE "totalinvoice.html"
#define SALES_REPORT_FILE "salesreport.html"

// Search function to match both name and dosage
Node* search(Node* root, const char* name, const char* dosageInput) {
    if (!root) return NULL;
    int cmp = strcmp(name, root->data.name);
    if (cmp == 0) {
        if (strcmp(dosageInput, root->data.dosage) == 0) {
            return root; // Name and dosage matched
        } else {
            return NULL; // Name matched but dosage did not match
        }
    }
    return (cmp < 0) ? search(root->left, name, dosageInput) : search(root->right, name, dosageInput);
}

// Replace '+' with space for URL encoding
void decode(char* str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == '+') str[i] = ' ';
    }
}

// Appending <tr> inside <tbody> of invoice HTML
void appendInvoiceToHTMLTable(const char* filename, const char* rowHTML) {
    FILE *file = fopen(filename, "r+");
    if (!file) {
        printf("<h2>Error opening invoice history file.</h2>");
        return;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    char *content = malloc(size + 1);
    if (!content) {
        fclose(file);
        return;
    }

    fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);

    // Find the closing </tbody> tag to append the row
    char *tbodyClose = strstr(content, "</tbody>");
    if (!tbodyClose) {
        free(content);
        return;
    }

    // Open the file for writing to append the new row before the closing </tbody>
    file = fopen(filename, "w");
    if (!file) {
        free(content);
        return;
    }

    long offset = tbodyClose - content;
    fwrite(content, 1, offset, file); // Write everything before </tbody>
    fprintf(file, "%s\n", rowHTML); // Append the new row here
    fprintf(file, "%s", tbodyClose); // Write the rest of the file

    fclose(file);
    free(content);
}


// Append to sales report file
// Append to sales report file (no need to change this if it's working as expected)
void appendSalesToReport(const char* filename, const char* rowHTML) {
    // Open the file for reading and writing (r+)
    FILE *file = fopen(filename, "r+");
    if (!file) {
        printf("<h2>Error opening sales report file.</h2>");
        return;
    }

    // Move to the end of the file to get its size
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);  // Move the file pointer to the start

    // Allocate memory to read the content of the file
    char *content = malloc(size + 1);
    if (!content) {
        fclose(file);
        printf("<h2>Memory allocation failed.</h2>");
        return;
    }

    // Read the entire content of the file into memory
    fread(content, 1, size, file);
    content[size] = '\0';  // Null-terminate the string
    fclose(file);  // Close the file after reading

    // Find the position of the <tbody> and </tbody> tags
    char *tbodyOpen = strstr(content, "<tbody>");
    char *tbodyClose = strstr(content, "</tbody>");

    if (!tbodyOpen || !tbodyClose) {
        // If <tbody> or </tbody> tags are not found, free memory and return
        free(content);
        printf("<h2>Couldn't find <tbody> and </tbody> tags in the file.</h2>");
        return;
    }

    // Check if the row is already in the report (to prevent duplication)
    if (strstr(content, rowHTML)) {
        free(content);
        return; // Exit if the row is already in the report
    }

    // Open the file again in write mode ("w") to overwrite the content
    FILE *out = fopen(filename, "w");
    if (!out) {
        free(content);
        printf("<h2>Failed to open file for writing.</h2>");
        return;
    }

    // Write everything before <tbody>
    fwrite(content, 1, tbodyOpen - content + 7, out);  // 7 is the length of <tbody>
    
    // Append the new rowHTML inside <tbody>
    fprintf(out, "%s\n", rowHTML); // Append the row here

    // Write the rest of the content after </tbody>
    fwrite(tbodyClose, 1, size - (tbodyClose - content), out);

    fclose(out);  // Close the output file
    free(content);  // Free allocated memory
}




int main() {
    printf("Content-Type: text/html\n\n");

    int len = atoi(getenv("CONTENT_LENGTH"));
    char *postData = malloc(len + 1);
    fread(postData, 1, len, stdin);
    postData[len] = '\0';

    char medicinename[100], customer[100], address[100], buydate[20];
    char mobile[20], dosage[50];
    int quantity = 0;
    float price = 0.0;

    sscanf(strstr(postData, "customername="), "customername=%99[^&]", customer);
    sscanf(strstr(postData, "medicinename="), "medicinename=%99[^&]", medicinename);
    sscanf(strstr(postData, "dosage="), "dosage=%49[^&]", dosage);
    sscanf(strstr(postData, "quantity="), "quantity=%d", &quantity);
    sscanf(strstr(postData, "price="), "price=%f", &price);
    sscanf(strstr(postData, "buydate="), "buydate=%19[^&]", buydate);
    sscanf(strstr(postData, "mobnum="), "mobnum=%19[^&]", mobile);
    sscanf(strstr(postData, "address="), "address=%99[^&]", address);
    free(postData);

    decode(customer); decode(medicinename); decode(dosage);
    decode(address); decode(mobile); decode(buydate);

    FILE *file = fopen(DATA_FILE, "rb");
    if (!file) {
        printf("<h2>Error loading database.</h2>");
        return 1;
    }
    Node* root = loadFromFile(file);
    fclose(file);

    // Search for the medicine by name and dosage
    Node* med = search(root, medicinename, dosage);

    if (!med || med->data.quantity < quantity) {
        printf("<html><body style='font-family:Arial;background:#f0f8ff;text-align:center;'>");
        printf("<div style='background:white;width:50%%;margin:100px auto;padding:30px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.1);'>");
        printf("<h2 style='color:black;'>Medicine not found, dosage mismatch, or insufficient stock.</h2>");
        printf("<br><a href='/sales.html' style='display:inline-block;padding:10px 20px;margin-top:20px;background:cadetblue;color:white;text-decoration:none;border-radius:5px;'>Back to Sales</a>");
        printf("</div></body></html>");
        return 1;
    }

    // Update the stock after the sale
    med->data.quantity -= quantity;
    strcpy(med->data.availability, med->data.quantity > 0 ? "In-Stock" : "Out-of-Stock");

    file = fopen(DATA_FILE, "wb");
    if (file) {
        saveToFile(root, file);
        fclose(file);
    }

    float total = quantity * price;
    char invoiceId[30];
    sprintf(invoiceId, "%ld", time(NULL));  // Invoice number = timestamp

    // Create a row for the new sale to append
    char summaryRow[4096];
    sprintf(summaryRow,
        "<tr><td>#%s</td><td>%s</td><td>%s</td><td>%.2f</td><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>",
        invoiceId, buydate, customer, total, quantity, dosage, medicinename, mobile);

    // Append to the invoice history file
    appendInvoiceToHTMLTable(INVOICE_HTML_FILE, summaryRow);

    // Append to the sales report
    appendSalesToReport(SALES_REPORT_FILE, summaryRow);

    // Show success page
    printf("<html><head><title>Invoice #%s</title>", invoiceId);
    printf("<style>");
    printf("body{font-family:Arial,sans-serif;background-color:#f0f8ff;margin:0;padding:20px;color:#333;}"); 
    printf("header{background-color:cadetblue;color:white;padding:10px 0;text-align:center;}"); 
    printf(".container{max-width:800px;margin:20px auto;padding:20px;background-color:white;border-radius:8px;box-shadow:0 2px 10px rgba(0,0,0,0.1);}"); 
    printf("h1,h2{margin:0;}"); 
    printf("table{width:100%%;border-collapse:collapse;margin-bottom:20px;}"); 
    printf("th,td{border:1px solid #ccc;padding:10px;text-align:left;}"); 
    printf("th{background-color:cadetblue;color:white;}"); 
    printf(".print-button{background-color:cadetblue;color:white;border:none;padding:10px 20px;border-radius:5px;cursor:pointer;font-size:1em;margin-top:10px;}"); 
    printf(".print-button:hover{background-color:#5f9ea0;}"); 
    printf("footer{text-align:center;margin-top:20px;font-size:0.9em;}"); 
    printf("a{text-decoration:none;}"); 
    printf("</style></head>");

    printf("<body>");
    printf("<header>");
    printf("<h1>Mother Pharmacy</h1>");
    printf("<h2>Invoice</h2>");
    printf("</header>");

    printf("<div class='container'>");

    // Success message
    printf("<center><h2 style='color:green;margin-bottom:20px;'>Medicine Bought Successfully!</h2></center>");

    printf("<div class='customer-details'>");
    printf("<h3>Customer Details</h3>");
    printf("<table>");
    printf("<tr><th>Customer Name</th><td>%s</td></tr>", customer);
    printf("<tr><th>Address</th><td>%s</td></tr>", address);
    printf("<tr><th>Date</th><td>%s</td></tr>", buydate);
    printf("<tr><th>Mobile Number</th><td>%s</td></tr>", mobile);
    printf("<tr><th>Invoice Number</th><td>#%s</td></tr>", invoiceId);
    printf("</table>");
    printf("</div>");

    printf("<div class='invoice-details'>");
    printf("<h3>Invoice Details</h3>");
    printf("<table>");
    printf("<tr><th>Item</th><th>Quantity</th><th>Price</th><th>Subtotal</th></tr>");
    printf("<tr>");
    printf("<td>%s</td>", medicinename);
    printf("<td>%d</td>", quantity);
    printf("<td>%.2f</td>", price);
    printf("<td>%.2f</td>", quantity * price);
    printf("</tr>");

    // Subtotal, Tax, Grand Total
    float subtotal = quantity * price;
    float tax = subtotal * 0.05;
    float grandtotal = subtotal + tax;

    printf("<tr><td colspan='3' style='text-align:right;'>Subtotal</td><td>%.2f</td></tr>", subtotal);
    printf("<tr><td colspan='3' style='text-align:right;'>Tax (5%%)</td><td>%.2f</td></tr>", tax);
    printf("<tr><td colspan='3' style='text-align:right;font-weight:bold;'>Grand Total</td><td><strong>%.2f</strong></td></tr>", grandtotal);

    printf("</table>");
    printf("</div>");

    printf("<button class='print-button' onclick='window.print()'> Print Invoice</button>");
    printf("<br><br><a href='/sales.html' class='print-button' style='background:cadetblue;'> Back to Sales</a>");

    printf("</div>"); // container
    printf("<footer><p>&copy; 2025 Mother Pharmacy. All rights reserved.</p></footer>");
    printf("</body></html>");

    return 0;
}

