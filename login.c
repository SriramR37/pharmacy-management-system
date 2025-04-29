#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define FILENAME "C:/Apache24/cgi-bin/users.txt"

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
    char username[50], password[50];
    char file_username[50], file_password[50];
    char decoded_input[1024];
    int found = 0;

    data = getenv("CONTENT_LENGTH");
    if (data == NULL) {
        printf("Content-type: text/html\n\n");
        printf("<html><body><h1>Error: No data received.</h1></body></html>");
        return 1;
    }

    int length = atoi(data);
    char *input = malloc(length + 1);
    if (!input) {
        printf("Content-type: text/html\n\n");
        printf("<html><body><h1>Error: Memory allocation failed.</h1></body></html>");
        return 1;
    }

    fread(input, 1, length, stdin);
    input[length] = '\0';

    url_decode(input, decoded_input, sizeof(decoded_input));
    sscanf(decoded_input, "username=%49[^&]&password=%49s", username, password);

    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Content-type: text/html\n\n");
        printf("<html><body><h1>Error opening file!</h1></body></html>");
        free(input);
        return 1;
    }

    while (fscanf(file, "%49s %49s", file_username, file_password) == 2) {
        if (strcmp(username, file_username) == 0 && strcmp(password, file_password) == 0) {
            found = 1;
            break;
        }
    }

    fclose(file);
    free(input);

    if (found) {
        // Redirect to dashboard
        printf("Status: 302 Found\r\n");
        printf("Location: /dashboard.html\r\n\r\n");
    } else {
        // Stay on login page or show error
        printf("Content-type: text/html\n\n");
        printf("<html><head><style>\n");
        printf("body {font-family: Arial, sans-serif; background-color: #f0f8ff; margin: 0; padding: 0; text-align: center;}\n");
        printf(".container {background-color: gray; color: white; padding: 30px; border-radius: 8px; width: 50%%; margin: 100px auto;}\n");
        printf(".button {padding: 10px 20px; background-color: cadetblue; color: white; text-decoration: none; border-radius: 5px; font-size: 16px;}\n");
        printf(".button:hover {background-color: #4682b4;}\n");
        printf("</style></head>\n");
        printf("<body>\n");
        printf("<div class='container'>\n");
        printf("<h1>Invalid username or password.</h1>\n");
        printf("<a href='Loginpage.html' class='button'>Back</a>\n");
        printf("</div>\n");
        printf("</body></html>\n");
    }

    return 0;
}

