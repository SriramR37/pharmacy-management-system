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
        printf("Location: /Dashboard1.html\r\n\r\n");
    } else {
        // Stay on login page or show error
        printf("Content-type: text/html\n\n");
printf("<html><head><style>"
       "body { margin: 0; padding: 0; height: 100vh; display: flex; justify-content: center; align-items: center; background-color: cadetblue; }"
       ".message-box { background-color: white; padding: 40px; border-radius: 10px; text-align: center; color: red; }"
       ".back-button { margin-top: 20px; padding: 10px 20px; background-color: black; color: white; border: none; border-radius: 5px; cursor: pointer; text-decoration: none; }"
       ".back-button:hover { background-color: green; }"
       "</style></head><body>"
       "<div class='message-box'>"
       "<h1>Invalid username or password.</h1>"
       "<a href='Loginpage.html' class='back-button'>Back to Login</a>"
       "</div>"
       "</body></html>");

        
        
    }

    return 0;
}

