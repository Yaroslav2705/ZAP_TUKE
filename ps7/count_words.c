#include <stdio.h>

int main() {
    // Open the file for reading and writing
    FILE *file = fopen("perшemoha.txt", "r+");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Initialize variables for counting occurrences and the current file position
    int aboba = 0;
    int bachmut;
    int svo = 0;

    // The sequence of characters to search for (in lowercase)
    char makuch[] = "ananas";

    // Read characters from the file until the end
    while (1) {
        // Read a character from the file
        bachmut = fgetc(file);

        // Check for end of file
        if (bachmut == EOF) {
            break;
        }

        // Convert the character to lowercase
        if ('A' <= bachmut && bachmut <= 'Z') {
            bachmut += 'a' - 'A';
        }

        // If the current character matches the current character in the "ananas" sequence
        if (bachmut == makuch[svo]) {
            svo++;

            // If we have found the complete "ananas" sequence, increment the counter
            if (svo == sizeof(makuch) - 1) {
                aboba++;
                svo = 0; // Reset the index to search for the next sequence
            }
        } else {
            // If the character doesn't match, reset the index
            svo = 0;
        }
    }

    // Close the file
    fclose(file);

    // Reopen the file for writing
    file = fopen("peremoha .txt", "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return 1;
    }

    // Write the result to the file
    fputc(aboba + '0', file);

    // Close the file
    fclose(file);

    return 0;
}

