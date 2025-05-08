#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

Node* root = NULL;

void parse(char* data, const char* key, char* value) {
    char* start = strstr(data, key);
    if (!start) return;
    start += strlen(key) + 1;

    char* end = strchr(start, '&');
    if (!end) end = start + strlen(start);

    strncpy(value, start, end - start);
    value[end - start] = '\0';

    // Decode '+' and '%20'
    for (int i = 0; value[i]; i++) {
        if (value[i] == '+') value[i] = ' ';
        else if (value[i] == '%') {
            char hex[3] = {value[i+1], value[i+2], '\0'};
            value[i] = strtol(hex, NULL, 16);
            memmove(&value[i+1], &value[i+3], strlen(&value[i+3])+1);
        }
    }
}

int main() {
    printf("Content-Type: text/html\n\n");

    int len = atoi(getenv("CONTENT_LENGTH"));
    char *data = malloc(len + 1);
    fread(data, 1, len, stdin);
    data[len] = '\0';

    Medicine med;
    char quantityStr[20], priceStr[20];

    parse(data, "medicinename", med.name);
    parse(data, "dosage", med.dosage);
    parse(data, "quantity", quantityStr);
    parse(data, "price", priceStr);
    parse(data, "expdate", med.exp_date);
    parse(data, "availability", med.availability);

    med.quantity = atoi(quantityStr);
    med.price = atof(priceStr);

    FILE* fp = fopen("medicines.dat", "rb");
    if (fp) {
        root = loadFromFile(fp);
        fclose(fp);
    }

    root = insert(root, med);

    fp = fopen("medicines.dat", "wb");
    if (fp) {
        saveToFile(root, fp);
        fclose(fp);
    }

    printf("<html><body><h2>%s added successfully!</h2>", med.name);
    printf("<a href='/medicine.html'>Go Back</a></body></html>");

    free(data);
    return 0;
}

