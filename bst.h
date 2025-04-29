#ifndef BST_H
#define BST_H

typedef struct Medicine {
    char name[100];
    char dosage[50];
    int quantity;
    float price;
    char exp_date[20];
    char availability[20];
} Medicine;

typedef struct Node {
    Medicine data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(Medicine med);
Node* insert(Node* root, Medicine med);
void displayMedicines(Node* root);
void saveToFile(Node* root, FILE* fp);
Node* loadFromFile(FILE* fp);

#endif

