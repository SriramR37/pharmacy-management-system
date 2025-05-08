#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

#define DATA_FILE "medicines.dat"

Node* root = NULL;

Node* search(Node* root, const char* name) {
    if (root == NULL) return NULL;
    int cmp = strcmp(name, root->data.name);
    if (cmp == 0) return root;
    else if (cmp < 0) return search(root->left, name);
    else return search(root->right, name);
}

void updateMedicine(Node* node, const Medicine* newData) {
    if (node == NULL) return;
    node->data = *newData;
    if (newData->quantity > 0)
        strcpy(node->data.availability, "In-Stock");
    else
        strcpy(node->data.availability, "Out-of-Stock");
}

int main() {
    printf("Content-Type: text/html\n\n");
    printf("<html><head><title>Update Medicine</title>");
    printf("<style>body{font-family:sans-serif;background-color:cadetblue;color:white;text-align:center;} ");
    printf("a{text-decoration:none;border-radius:5px;background-color:cadetblue;color:black;padding:10px;margin-left:20px;}");
    printf("a:hover{background-color:green;color:black;}");
    printf(".box{background:white;color:black;padding:20px;margin:50px auto;width:80%%;border-radius:10px;}</style>");
    printf("</head><body><div class='box'>");

    char* contentLength = getenv("CONTENT_LENGTH");
    if (contentLength == NULL) {
        printf("<p><strong>Error:</strong> No form data received.</p></div></body></html>");
        return 0;
    }

    int len = atoi(contentLength);
    char* postData = malloc(len + 1);
    fread(postData, 1, len, stdin);
    postData[len] = '\0';

    // Declare form fields
    char name[100] = "", dosage[50] = "", exp_date[20] = "", availability[20] = "";
    int quantity = 0;
    float price = 0.0;
    char* ptr;

    // Safely extract form values
    ptr = strstr(postData, "medicinename=");
    if (ptr) { ptr += strlen("medicinename="); sscanf(ptr, "%99[^&]", name); }

    ptr = strstr(postData, "dosage=");
    if (ptr) { ptr += strlen("dosage="); sscanf(ptr, "%49[^&]", dosage); }

    ptr = strstr(postData, "quantity=");
    if (ptr) { ptr += strlen("quantity="); sscanf(ptr, "%d", &quantity); }

    ptr = strstr(postData, "price=");
    if (ptr) { ptr += strlen("price="); sscanf(ptr, "%f", &price); }

    ptr = strstr(postData, "expdate=");
    if (ptr) { ptr += strlen("expdate="); sscanf(ptr, "%19[^&]", exp_date); }

    ptr = strstr(postData, "availability=");
    if (ptr) { ptr += strlen("availability="); sscanf(ptr, "%19[^&]", availability); }

    // Decode '+' into space
    for (int i = 0; name[i]; i++) if (name[i] == '+') name[i] = ' ';
    for (int i = 0; dosage[i]; i++) if (dosage[i] == '+') dosage[i] = ' ';
    for (int i = 0; exp_date[i]; i++) if (exp_date[i] == '+') exp_date[i] = ' ';
    for (int i = 0; availability[i]; i++) if (availability[i] == '+') availability[i] = ' ';

    if (strlen(name) == 0) {
        printf("<p><strong>Error:</strong> Medicine name is required.</p>");
        printf("</div></body></html>");
        free(postData);
        return 0;
    }

    FILE* file = fopen(DATA_FILE, "rb");
    if (!file) {
        printf("<p><strong>Error:</strong> Could not open medicine database.</p>");
        printf("</div></body></html>");
        free(postData);
        return 0;
    }

    root = loadFromFile(file);
    fclose(file);

    Node* found = search(root, name);
    if (found) {
        Medicine updated;
        strcpy(updated.name, name);
        strcpy(updated.dosage, dosage);
        updated.quantity = quantity;
        updated.price = price;
        strcpy(updated.exp_date, exp_date);
        strcpy(updated.availability, availability); // Will be auto-fixed below

        updateMedicine(found, &updated);

        file = fopen(DATA_FILE, "wb");
        if (file) {
            saveToFile(root, file);
            fclose(file);
            printf("<h2> Medicine '%s' updated successfully.</h2>", name);
        } else {
            printf("<p><strong>Error:</strong> Could not save updated data.</p>");
        }
    } else {
        printf("<p> Medicine '%s' not found </p>", name);
    }

    printf("<a href='updatemed.html'>Go Back</a>");
    printf("<a href='dispmed.cgi'>View All Medicines</a>");
    printf("</div></body></html>");

    free(postData);
    return 0;
}

