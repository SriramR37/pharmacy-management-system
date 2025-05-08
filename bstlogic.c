#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

Node* createNode(Medicine med) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = med;

    // Auto-fill availability
    if (med.quantity > 0)
        strcpy(newNode->data.availability, "In-Stock");
    else
        strcpy(newNode->data.availability, "Out-of-Stock");

    newNode->left = newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, Medicine med) {
    if (root == NULL) return createNode(med);

    if (strcmp(med.name, root->data.name) < 0)
        root->left = insert(root->left, med);
    else if (strcmp(med.name, root->data.name) > 0)
        root->right = insert(root->right, med);
    else
        printf("Duplicate medicine not inserted.\n");

    return root;
}

void displayMedicines(Node* root) {
    if (root == NULL) return;

    displayMedicines(root->left);

    printf("<h3>%s</h3>", root->data.name);
    printf("<ul>");
    printf("<li>Dosage: %s</li>", root->data.dosage);
    printf("<li>Quantity: %d</li>", root->data.quantity);
    printf("<li>Price: ?%.2f</li>", root->data.price);
    printf("<li>Expiry: %s</li>", root->data.exp_date);
    printf("<li>Availability: %s</li>", root->data.availability);
    printf("</ul><hr>");

    displayMedicines(root->right);
}

void saveToFile(Node* root, FILE* fp) {
    if (root == NULL) return;
    fwrite(&root->data, sizeof(Medicine), 1, fp);
    saveToFile(root->left, fp);
    saveToFile(root->right, fp);
}

Node* loadFromFile(FILE* fp) {
    Node* root = NULL;
    Medicine med;
    while (fread(&med, sizeof(Medicine), 1, fp) == 1) {
        root = insert(root, med);
    }
    return root;
}

