#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define FILENAME "C:/Apache24/cgi-bin/users.txt"

// Safe URL decoder
void url_decode(char *src, char *dest, int max_len) {
    char *p = src;
    char *q = dest;
    int len = 0;

    while (*p && len < max_len - 1) {
        if (*p == '%' && *(p + 1) && *(p + 2)) {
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

    // Print HTTP header
    printf("Content-type: text/html\n\n");

    // Get content length from environment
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

    // Decode the input
    char decoded_input[1024];
    url_decode(input, decoded_input, sizeof(decoded_input));
    // Parse from decoded input
    sscanf(decoded_input, "username=%49[^&]&password=%49[^&]&cpassword=%49[^&]",
           username, password, confirm_password);


    // Match passwords
    if (strcmp(password, confirm_password) != 0) {
        printf("<h3 style='color:red;'>Error: Passwords do not match.</h3>");
        free(input);
        printf("</body></html>");
        return 1;
    }

    // Save to file
    FILE *file = fopen(FILENAME, "a");
    if (file == NULL) {
        printf("<h3>Error opening file!</h3>");
        free(input);
        printf("</body></html>");
        return 1;
    }

    fprintf(file, "%s %s\n", username, password);
    fclose(file);
    free(input);

printf("<html><head><style>"
       "body { margin: 0; padding: 0; height: 100vh; display: flex; justify-content: center; align-items: center; background-color: cadetblue; }"
       ".message-box { background-color: white; padding: 40px; border-radius: 10px; text-align: center; color: Green; }"
       ".back-button { margin-top: 20px; padding: 10px 20px; background-color: black; color: white; border: none; border-radius: 5px; cursor: pointer; text-decoration: none; }"
       ".back-button:hover { background-color: green; }"
       "</style></head><body>"
       "<div class='message-box'>"
       "<h1>Registration Sucessfull !.</h1>"
       "<a href='Loginpage.html' class='back-button'>Go to Login</a>"
       "</div>"
       "</body></html>");

    return 0;
}

