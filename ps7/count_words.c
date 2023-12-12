#include <stdio.h>

int main() {
    // Open the file for reading and writing
    FILE *file = fopen("peremoha.txt", "r+");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Initialize variables for counting occurrences and the current file position
    int count = 0;
    int currentChar;
    int ananasIndex = 0;

    // The sequence of characters to search for (in lowercase)
    char target[] = "ananas";

    // Read characters from the file until the end
    while (1) {
        // Read a character from the file
        currentChar = fgetc(file);

        // Check for end of file
        if (currentChar == EOF) {
            break;
        }

        // Convert the character to lowercase
        if ('A' <= currentChar && currentChar <= 'Z') {
            currentChar += 'a' - 'A';
        }

        // If the current character matches the current character in the "ananas" sequence
        if (currentChar == target[ananasIndex]) {
            ananasIndex++;

            // If we have found the complete "ananas" sequence, increment the counter
            if (ananasIndex == sizeof(target) - 1) {
                count++;
                ananasIndex = 0; // Reset the index to search for the next sequence
            }
        } else {
            // If the character doesn't match, reset the index
            ananasIndex = 0;
        }
    }

    // Move to the beginning of the file
    fseek(file, 0, SEEK_SET);

    // Write the result to the file
    fputc(count + '0', file);

    // Close the file
    fclose(file);

    return 0;
}

