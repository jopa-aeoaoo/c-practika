#include <stdio.h>
#include <string.h>
#define ALPHABET 26
void countt(const char text[], int count[ALPHABET])
{
    for (int i = 0; i < ALPHABET; i++) {
        count[i] = 0;
    }
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];

        if (c >= 'a' && c <= 'z') {
            count[c - 'a']++;
        } else if (c >= 'A' && c <= 'Z') {
            count[c - 'A']++;
        }
    }
}
int findtop(const int count[ALPHABET],
                   char top_letters[3],
                   int top_counts[3])
{
    int c[ALPHABET];
    char letters[ALPHABET];
    for (int i = 0; i < ALPHABET; i++) {
        c[i] = count[i];
        letters[i] = (char)('a' + i);
    }
    for (int i = 0; i < ALPHABET - 1; i++) {
        for (int j = 0; j < ALPHABET - 1 - i; j++) {
            int swap = 0;
            if (c[j] < c[j + 1]) {
                swap = 1;
            } else if (c[j] == c[j + 1] && letters[j] > letters[j + 1]) {
                swap = 1;
            }
            if (swap) {
                int tmp_count = c[j];
                c[j] = c[j + 1];
                c[j + 1] = tmp_count;
                char tmp_letter = letters[j];
                letters[j] = letters[j + 1];
                letters[j + 1] = tmp_letter;
            }
        }
    }
    int found = 0;
    for (int i = 0; i < ALPHABET && found < 3; i++) {
        if (c[i] > 0) {
            top_letters[found] = letters[i];
            top_counts[found] = c[i];
            found++;
        }
    }
    return found;
}
void printtop(const char top_letters[3],
                     const int top_counts[3],
                     int found)
{
    printf("Три самые частые буквы:\n");
    for (int i = 0; i < found; i++) {
        printf("%c: %d\n", top_letters[i], top_counts[i]);
    }
}
int main(void)
{
    char text[256];
    printf("Введите текст: ");
    if (!fgets(text, sizeof(text), stdin))
        return 1;
    text[strcspn(text, "\r\n")] = '\0';
    printf("Длина текста: %zu\n\n", strlen(text));

    int count[ALPHABET];
    char top_letters[3];
    int top_counts[3];
    int found;
    countt(text, count);
    found = findtop(count, top_letters, top_counts);
    printtop(top_letters, top_counts, found);
    return 0;
}
