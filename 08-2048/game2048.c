/* ===== Блок 1. Библиотеки ===== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
/* ===== Блок 2. Данные: история и создание поля ===== */
typedef struct { int *h, *s; int c, cap; } History;
int *alloc_board(int n) { return calloc((size_t)n * n, sizeof(int)); }
/* ===== Блок 3. Повороты поля ===== */
void reverse_row(int *a, int n, int r) {
    for (int c = 0; c < n / 2; c++) {
        int t = a[r * n + c]; a[r * n + c] = a[r * n + n - 1 - c]; a[r * n + n - 1 - c] = t;
    }
}
void transpose(int *a, int n) {
    for (int r = 0; r < n; r++)
        for (int c = r + 1; c < n; c++) {
            int t = a[r * n + c]; a[r * n + c] = a[c * n + r]; a[c * n + r] = t;
        }
}
/* ===== Блок 4. Сдвиг и слияние плиток ===== */
void slide_left(int *line, int n, int *score) {
    int w = 0, m = 0;
    for (int r = 0; r < n; r++) {
        if (!line[r]) continue;
        if (w > 0 && line[w - 1] == line[r] && !m) {
            line[w - 1] *= 2; *score += line[w - 1]; line[r] = 0; m = 1;
        } else {
            if (w != r) { line[w] = line[r]; line[r] = 0; }
            w++; m = 0;
        }
    }
}
/* ===== Блок 5. Выбор направления хода ===== */
void apply_move(int *a, int n, char dir, int *score) {
    if (dir == 'w') { transpose(a, n); for (int r = 0; r < n; r++) slide_left(&a[r * n], n, score); transpose(a, n); }
    else if (dir == 's') { transpose(a, n); for (int r = 0; r < n; r++) { reverse_row(a, n, r); slide_left(&a[r * n], n, score); reverse_row(a, n, r); } transpose(a, n); }
    else if (dir == 'a') { for (int r = 0; r < n; r++) slide_left(&a[r * n], n, score); }
    else if (dir == 'd') { for (int r = 0; r < n; r++) { reverse_row(a, n, r); slide_left(&a[r * n], n, score); reverse_row(a, n, r); } }
}
/* ===== Блок 6. Новая плитка ===== */
void spawn_tile(int *a, int n) {
    int emp = 0;
    for (int i = 0; i < n * n; i++) if (!a[i]) emp++;
    if (!emp) return;
    int pick = rand() % emp;
    for (int i = 0; i < n * n; i++) {
        if (!a[i]) {
            if (!pick) { a[i] = (rand() % 10 == 0) ? 4 : 2; return; }
            pick--;
        }
    }
}
/* ===== Блок 7. Проверка конца игры ===== */
int can_move(const int *a, int n) {
    for (int i = 0; i < n * n; i++) {
        if (!a[i]) return 1;
        if (i % n < n - 1 && a[i] == a[i + 1]) return 1;
        if (i / n < n - 1 && a[i] == a[i + n]) return 1;
    }
    return 0;
}
/* ===== Блок 8. Вывод поля ===== */
void print_board(const int *a, int n, int score) {
    printf("\nСчёт: %d\n", score);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) printf("%5d", a[r * n + c]);
        putchar('\n');
    }
}
/* ===== Блок 9. История ходов и отмена ===== */
int hist_push(History *h, const int *b, int sc, int n) {
    size_t cells = (size_t)n * n;
    if (h->c == h->cap) {
        int nc = h->cap ? h->cap * 2 : 16;
        int *nh = realloc(h->h, nc * cells * sizeof(int));
        int *ns = realloc(h->s, nc * sizeof(int));
        if (!nh || !ns) return 0;
        h->h = nh; h->s = ns; h->cap = nc;
    }
    memcpy(h->h + (size_t)h->c * cells, b, cells * sizeof(int));
    h->s[h->c++] = sc;
    return 1;
}
int hist_undo(History *h, int *b, int *sc, int n) {
    if (!h->c) return 0;
    h->c--;
    memcpy(b, h->h + (size_t)h->c * n * n, (size_t)n * n * sizeof(int));
    *sc = h->s[h->c];
    return 1;
}
/* ===== Блок 10. Ввод команды ===== */
char read_cmd(void) {
    char buf[16];
    if (scanf("%15s", buf) != 1) return 'q';
    int c = tolower((unsigned char)buf[0]);
    if (c == 'w' || c == 'a' || c == 's' || c == 'd' || c == 'u' || c == 'q') return c;
    if (!strcmp(buf, "8") || !strcmp(buf, "ц")) return 'w';
    if (!strcmp(buf, "2") || !strcmp(buf, "ы")) return 's';
    if (!strcmp(buf, "4") || !strcmp(buf, "ф")) return 'a';
    if (!strcmp(buf, "6") || !strcmp(buf, "в")) return 'd';
    return '?';
}
/* ===== Блок 11. main: запуск и подготовка ===== */
int main(int argc, char *argv[]) {
    int n = (argc > 1) ? atoi(argv[1]) : 4;
    if (n < 2 || n > 100) { printf("Ошибка: размер поля должен быть от 2 до 100.\n"); return 1; }
    int *board = alloc_board(n), *before = malloc((size_t)n * n * sizeof(int));
    if (!board || !before) { printf("Не хватило памяти.\n"); return 1; }
    History hist = {NULL, NULL, 0, 0};
    srand((unsigned)time(NULL));
    spawn_tile(board, n); spawn_tile(board, n);
    int score = 0, over = 0;
    printf("Игра 2048 (%dx%d). Ходы: w/a/s/d (или 8/4/2/6), u — отмена, q — выход.\n", n, n);
    print_board(board, n, score);
    /* ===== Блок 12. main: игровой цикл и завершение ===== */
    while (1) {
        printf(over ? "Игра окончена (u/q): " : "Ход: ");
        char cmd = read_cmd();
        if (cmd == 'q') break;
        if (cmd == 'u') {
            if (hist_undo(&hist, board, &score, n)) { over = !can_move(board, n); print_board(board, n, score); }
            else printf("История пуста.\n");
            continue;
        }
        if (cmd != 'w' && cmd != 'a' && cmd != 's' && cmd != 'd') { printf("Неизвестная команда.\n"); continue; }
        if (over) { printf("Ходов больше нет.\n"); continue; }
        memcpy(before, board, (size_t)n * n * sizeof(int));
        int old_sc = score;
        apply_move(board, n, cmd, &score);
        if (!memcmp(before, board, (size_t)n * n * sizeof(int))) {
            score = old_sc; printf("В эту сторону ход невозможен.\n"); continue;
        }
        hist_push(&hist, before, old_sc, n);
        spawn_tile(board, n);
        over = !can_move(board, n);
        print_board(board, n, score);
    }
    printf("Выход. Итоговый счёт: %d\n", score);
    free(board); free(before); free(hist.h); free(hist.s);
    return 0;
}

