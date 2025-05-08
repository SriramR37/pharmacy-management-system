#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

Node* root = NULL;

// Search by name
Node* search(Node* root, const char* name) {
    if (root == NULL) return NULL;

    int cmp = strcmp(name, root->data.name);
    if (cmp == 0) return root;
    else if (cmp < 0) return search(root->left, name);
    else return search(root->right, name);
}

// Display a single medicine in table format
void showMedicine(Node* med) {
	printf("<style>");
	printf("table { width: 100%%; border-collapse: collapse; }");
    printf("th, td { padding: 12px; border: 1px solid #ddd; }");
    printf("th { background-color: cadetblue; color: white; }");
    printf("tr:nth-child(even) { background-color: #f2f2f2; }");
    printf("</style>");
    printf("<table border='1' width='100%%'>");
    printf("<tr><th>Name</th><th>Dosage</th><th>Quantity</th><th>Price</th><th>Expiry</th><th>Availability</th></tr>");
    printf("<tr>");
    printf("<td>%s</td>", med->data.name);
    printf("<td>%s</td>", med->data.dosage);
    printf("<td>%d</td>", med->data.quantity);
    printf("<td>%.2f</td>", med->data.price);
    printf("<td>%s</td>", med->data.exp_date);
    printf("<td>%s</td>", med->data.availability);
    printf("</tr></table>");
}

// Display only "In-Stock" medicines
void showAvailable(Node* root) {
    if (root == NULL) return;
    showAvailable(root->left);
    if (strcmp(root->data.availability, "In-Stock") == 0) {
        showMedicine(root);
        printf("<br>");
    }
    showAvailable(root->right);
}

int main() {
    printf("Content-Type: text/html\n\n");
    printf("<html><head><title>Search Medicine</title>");
    printf("<style>body{font-family:sans-serif;background-color:cadetblue;color:black;text-align:center;} ");
    printf(".box{background:white;color:black;padding:20px;margin:50px auto;width:80%%;border-radius:10px;} ");
    printf("a{border:5px; background-color:cadetblue; padding:10px;color:black;text-decoration:none;border-radius:4px; margin:10px;}");
    printf("a:hover{background-color:green;color:black;}");
    printf("input{padding:10px;border-radius:5px;margin-bottom:10px;}</style></head><body>");
    printf("<div class='box'>");
    printf("<h2>Search Medicine</h2>");
    printf("<form method='GET' action='searchmed.cgi'>");
    printf("<input type='text' name='search' placeholder='Enter name' required>");
    printf("<input type='submit' value='Search'>");
    printf("</form><hr>");

    FILE* file = fopen("medicines.dat", "rb");
    if (file) {
        root = loadFromFile(file);
        fclose(file);

        // Always display available medicines
        printf("<h3>Currently Available Medicines:</h3>");
        showAvailable(root);
        printf("<hr>");

        // Search logic
        char* query = getenv("QUERY_STRING");
        if (query != NULL && strstr(query, "search=")) {
            char name[100];
            sscanf(query, "search=%s", name);

            // Convert '+' to space
            for (int i = 0; name[i]; i++) {
                if (name[i] == '+') name[i] = ' ';
            }

            Node* found = search(root, name);
            if (found) {
                printf("<h3>Medicine Found:</h3>");
                showMedicine(found);
            } else {
                printf("<p>Medicine '%s' not found.</p>", name);
            }
        }

    } else {
        printf("<p>Cannot open medicine database.</p>");
    }

    printf("<br><a href='/medicine.html'>+Add Medicine</a>");
    printf("<a href='Medicinedash.html'>Back</a>");
    printf("</div></body></html>");
    return 0;
}

