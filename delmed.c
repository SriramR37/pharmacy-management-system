#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

Node* root = NULL;

Node* search(Node* root, const char* name) {
    if (root == NULL) return NULL;
    int cmp = strcmp(name, root->data.name);
    if (cmp == 0) return root;
    else if (cmp < 0) return search(root->left, name);
    else return search(root->right, name);
}

Node* deleteMedicine(Node* root, char* name) {
    if (root == NULL) return NULL;

    int cmp = strcmp(name, root->data.name);
    if (cmp < 0)
        root->left = deleteMedicine(root->left, name);
    else if (cmp > 0)
        root->right = deleteMedicine(root->right, name);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }

        Node* minNode = root->right;
        while (minNode->left != NULL)
            minNode = minNode->left;

        root->data = minNode->data;
        root->right = deleteMedicine(root->right, minNode->data.name);
    }
    return root;
}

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

int main() {
    printf("Content-Type: text/html\n\n");

    printf("<html><head><title>Delete Medicine</title>");
    printf("<style>body{font-family:sans-serif;background-color:cadetblue;color:black;text-align:center;} ");
    printf("a{text-decoration:none; border-radius:5px; padding:10px;margin-left:20px; background-color:cadetblue;color:black;}");
    printf("a:hover{background-color:green; color:black;}");
    printf(".box{background:white;color:black;padding:20px;margin:50px auto;width:80%%;border-radius:10px;}</style>");
    printf("</head><body><div class='box'>");

    int len = atoi(getenv("CONTENT_LENGTH"));
    char *postData = malloc(len + 1);
    fread(postData, 1, len, stdin);
    postData[len] = '\0';

    char name[100];
    sscanf(postData, "medicinename=%99s", name);
    for (int i = 0; name[i]; i++) if (name[i] == '+') name[i] = ' ';

    // Load BST from file
    FILE* file = fopen("medicines.dat", "rb");
    if (file) {
        root = loadFromFile(file);
        fclose(file);

        Node* found = search(root, name);
        if (found) {
            printf("<h2>Medicine Deleted:</h2>");
            showMedicine(found);
            root = deleteMedicine(root, name);

            // Save updated tree
            file = fopen("medicines.dat", "wb");
            if (file) {
                saveToFile(root, file);
                fclose(file);
            }
        } else {
            printf("<p>Medicine '%s' not found.</p>", name);
        }
    } else {
        printf("<p>Error loading medicine database.</p>");
    }

    printf("<a href='deletemed.html'>Go Back</a>");
    printf("<a href='dispmed.cgi'>View All Medicines</a>");
    printf("</div></body></html>");

    free(postData);
    return 0;
}

