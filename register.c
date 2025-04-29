#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define FILENAME "C:/Apache24/cgi-bin/users.txt"

// Safe URL decode function
void url_decode(char *src, char *dest, int max_len) {
    char *p = src;
    char *q = dest;
    int len = 0;

    while (*p && len < max_len - 1) {
        if (*p == '%' && *(p+1) && *(p+2)) {
            int value;
            sscanf(p + 1, "%2x", &value);
            *q++ = (char)value;
            p += 3;
        } else if (*p == '+') {
            *q++ = ' ';
            p++;
        } else {
            *q++ = *p++;
        }
        len++;
    }
    *q = '\0';
}

int main() {
    char *data;
    char username[50];
    char password[50];
    char confirm_password[50];

    // Print the HTTP header
    printf("Content-type: text/html\n\n");

    // Get the content length
    data = getenv("CONTENT_LENGTH");
    if (data == NULL) {
        printf("<html><body><h1>Error: No data received.</h1></body></html>");
        return 1;
    }

    int length = atoi(data);
    char *input = malloc(length + 1);
    if (!input) {
        printf("<html><body><h1>Error: Memory allocation failed.</h1></body></html>");
        return 1;
    }

    fread(input, 1, length, stdin);
    input[length] = '\0';

    // Use larger buffer for decoded input
    char decoded_input[1024];
    url_decode(input, decoded_input, sizeof(decoded_input));

    // Parse the decoded input
    sscanf(decoded_input, "username=%49[^&]&password=%49[^&]&cpassword=%49[^&]", username, password, confirm_password);

    // Output debug info
    printf("<html><body>");
    printf("<h1>Debug Information</h1>");
    printf("<p>Username: %s</p>", username);
    printf("<p>Password: %s</p>", password);
    printf("<p>Confirm Password: %s</p>", confirm_password);

    // Password match check
    if (strcmp(password, confirm_password) != 0) {
        printf("<h1>Error: Passwords do not match.</h1>");
        free(input);
        printf("</body></html>");
        return 1;
    }

    // Save to file
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        printf("<h1>Error opening file!</h1>");
        free(input);
        printf("</body></html>");
        return 1;
    }

    fprintf(file, "%s %s\n", username, password);
    fclose(file);

    free(input);

    // Success message
    printf("<h1>Registration successful!</h1>");
    printf("</body></html>");

    return 0;
}

