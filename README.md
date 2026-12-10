# c-practice

Практические работы по языку C: от «hello world» до игры 2048 с динамической памятью и откатом ходов.

## Что тут есть

| Папка | Тема | Программы |
|-------|------|-----------|
| [01-intro](01-intro) | Первые программы | `hello`, `hello-project`, `point-in-region`, `matrix-print` |
| [02-basics](02-basics) | Циклы и цифры числа | `reverse-number`, `powers-of-two`, `digit-sum` |
| [03-pattern](03-pattern) | Вложенные циклы, узор из букв | `letter-pyramid` |
| [04-bits](04-bits) | Битовые операции | `count-zero-bits`, `replace-bit` |
| [05-signals](05-signals) | Массивы: энергия сигнала, поиск пауз | `signal-energy`, `pause-detection` |
| [06-matrices](06-matrices) | Матрицы, определитель, метод Крамера | `matrix-fill`, `solve-linear-system` |
| [07-strings](07-strings) | Строки, частота букв | `letter-frequency` |
| [08-2048](08-2048) | Игра 2048, динамическая память | `game2048` |

Практическая работа 9 (Git) лежит в отдельном репозитории:
[jopa-aeoaoo/9lab](https://github.com/jopa-aeoaoo/9lab/blob/main/lab9_git/README.md).

## Как собрать и запустить

Нужны `gcc` и `make`.

```bash
make                                   # собрать всё в папку build/
./build/07-strings/letter-frequency    # запустить одну программу
make run P=02-basics/digit-sum         # собрать и запустить одну программу
make test                              # прогнать автотесты
make clean                             # удалить build/
```

Одну программу можно собрать и без `make`:

```bash
gcc -std=c11 -Wall -Wextra -pedantic 07-strings/letter-frequency.c -o letter-frequency
```

Программам с `math.h` (`solve-linear-system`) нужен флаг `-lm`; в `Makefile` он уже есть.

## Структура

```text
c-practice/
  README.md
  Makefile
  tests/run-tests.sh     автотесты (make test)
  01-intro/              в каждой папке: исходники и README с описанием
  02-basics/
  ...
  08-2048/
```

## Проверка

Все программы собираются с `-Wall -Wextra -pedantic` без предупреждений.
`game2048`, `solve-linear-system`, `letter-frequency`, `signal-energy` и `pause-detection`
дополнительно проверены под AddressSanitizer и UBSan (ошибок нет).
`make test` запускает детерминированные программы и сравнивает вывод с ожидаемым
(`signal-energy` и `game2048` используют случайные числа, поэтому в тесты не входят).
