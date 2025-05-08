// checklowstock.cgi
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"  // Your bst.h

#define DATA_FILE "medicines.dat"
#define LOW_STOCK_THRESHOLD 5

Node* load_medicines() {
    FILE* file = fopen(DATA_FILE, "rb");
    if (!file) return NULL;
    Node* root = loadFromFile(file);
    fclose(file);
    return root;
}

int hasLowStock(Node* root) {
    if (!root) return 0;
    if (root->data.quantity <= LOW_STOCK_THRESHOLD)
        return 1;
    if (hasLowStock(root->left))
        return 1;
    if (hasLowStock(root->right))
        return 1;
    return 0;
}

int main() {
    printf("Content-Type: text/plain\n\n");

    Node* root = load_medicines();
    if (root && hasLowStock(root)) {
        printf("1"); // 1 = Low stock exists
    } else {
        printf("0"); // 0 = No low stock
    }
    return 0;
}

