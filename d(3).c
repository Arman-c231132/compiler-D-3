#include <stdio.h>

int main() {
    char code[2000];
    char cleaned[2000];
    int i = 0, j = 0;

    printf("Enter your C/C++ code (type END to stop):\n");

    // ------------ Take multi-line input ------------
    char line[200];
    while (1) {
        gets(line);          // Take a line from user

        // If user types END → stop input
        if (line[0] == 'E' && line[1] == 'N' && line[2] == 'D' && line[3] == '\0') {
            break;
        }

        // append line to code buffer
        int k = 0;
        while (line[k] != '\0') {
            code[i++] = line[k++];
        }
        code[i++] = '\n';   // keep newline
    }
    code[i] = '\0';         // end string


    // ------------ Remove comments ------------
    i = 0;
    while (code[i] != '\0') {

        // ---- Single-line Comment (// ...) ----
        if (code[i] == '/' && code[i + 1] == '/') {
            i += 2; // skip //
            while (code[i] != '\n' && code[i] != '\0') {
                i++; // skip until newline
            }
            continue;
        }

        // ---- Multi-line Comment (/* ... */) ----
        if (code[i] == '/' && code[i + 1] == '*') {
            i += 2; // skip /*

            while (code[i] != '\0' && !(code[i] == '*' && code[i + 1] == '/')) {
                i++; // skip inside
            }
            if (code[i] != '\0') i += 2; // skip */
            continue;
        }

        // ---- Normal character ----
        cleaned[j++] = code[i++];
    }

    cleaned[j] = '\0';


    // ------------ Output Cleaned Code ------------
    printf("\nCleaned Code:\n\n");
    printf("%s", cleaned);

    return 0;
}
