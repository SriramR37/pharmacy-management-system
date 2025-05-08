#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bst.h"  // Include your bst.h

#define DATA_FILE "medicines.dat"

// Function to load medicines from the file into the BST
Node* load_medicines() {
    FILE* file = fopen(DATA_FILE, "rb");
    if (!file) return NULL;
    Node* root = loadFromFile(file);  // Assume loadFromFile is implemented
    fclose(file);
    return root;
}

// Function to check for expired medicines
int hasExpiredStock(Node* root, const char* current_date) {
    if (!root) return 0;

    // Compare exp_date with current date
    if (strcmp(root->data.exp_date, current_date) <= 0) {
        return 1;  // Expired medicine found
    }

    if (hasExpiredStock(root->left, current_date)) return 1;
    if (hasExpiredStock(root->right, current_date)) return 1;

    return 0;
}

// Function to get the current date in "YYYY-MM-DD" format
void get_current_date(char* buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

int main() {
    // Set content type to plain text as per your requirement
    printf("Content-Type: text/plain\n\n");

    // Get the current date
    char current_date[11];  // Date format: YYYY-MM-DD
    get_current_date(current_date);

    // Load medicines into the BST
    Node* root = load_medicines();

    if (root && hasExpiredStock(root, current_date)) {
        printf("1"); // Expired stock found
    } else {
        printf("0"); // No expired stock
    }

    return 0;
}

