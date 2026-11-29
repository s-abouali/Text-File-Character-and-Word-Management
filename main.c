#include <stdio.h>
#include <string.h>

// 1. Delete all occurrences of a character
void delete_character(char c, FILE *F) {
    int character;
    FILE *g = fopen("deleted_character.txt", "w");

    if (g == NULL) {
        printf("Error opening output file!");
        return;
    }

    while ((character = fgetc(F)) != EOF) {
        if (character != c) {
            fputc(character, g);
        }
    }

    fclose(g);
}

// 2. Convert file contents to uppercase
void convert_to_uppercase(FILE *F) {
    int character;
    FILE *l = fopen("uppercase.txt", "w");

    if (l == NULL) {
        printf("Error opening output file!");
        return;
    }

    while ((character = fgetc(F)) != EOF) {
        if (character >= 'a' && character <= 'z') {
            character = character - 32;
        }

        fputc(character, l);
    }

    fclose(l);
}

// 3. Count occurrences of a word
int count_occurrences(char word[], FILE *F) {
    char current_word[100];
    int count = 0;

    while (fscanf(F, "%99s", current_word) != EOF) {
        if (strcmp(word, current_word) == 0) {
            count++;
        }
    }

    return count;
}

// 4. Find the longest word
void find_longest_word(FILE *F) {
    char word[100], longest_word[100];
    int length, max = 0;

    while (fscanf(F, "%99s", word) != EOF) {
        length = strlen(word);

        if (length >= max) {
            max = length;
            strcpy(longest_word, word);
        }
    }

    if (max == 0) {
        printf("The file is empty.\n");
    }
    else {
        printf("The longest word is: %s\n", longest_word);
        printf("Its length is: %d\n", max);
    }
}

// 5. Test all functions
int main() {
    FILE *F;
    int n;

    // 1. Delete a character
    F = fopen("text.txt", "r");
    if (F != NULL) {
        delete_character('a', F);
        fclose(F);
    }

    // 2. Convert to uppercase
    F = fopen("text.txt", "r");
    if (F != NULL) {
        convert_to_uppercase(F);
        fclose(F);
    }

    // 3. Count word occurrences
    F = fopen("text.txt", "r");
    if (F != NULL) {
        n = count_occurrences("hello", F);
        printf("Number of occurrences: %d\n", n);
        fclose(F);
    }

    // 4. Find the longest word
    F = fopen("text.txt", "r");
    if (F != NULL) {
        find_longest_word(F);
        fclose(F);
    }

    return 0;
}
