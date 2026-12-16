# c-practika

Практические работы по языку C: от «hello world» до игры 2048 с динамической
памятью и откатом ходов, длинной арифметики и лабораторной по Git.

## Что тут есть

| Папка | Тема | Программы |
|-------|------|-----------|
| [00-output-and-types](00-output-and-types) | Вывод и типы данных | `hello`, `task1-output`, `task2-overflow`, `task3-types`, `task4-sqrt` |
| [01-conditions](01-conditions) | Условные операторы | `leap-year`, `temperature`, `point-in-shape`, `doppler` |
| [02-basics](02-basics) | Циклы и цифры числа | `reverse-number`, `powers-of-two`, `digit-sum` |
| [03-pattern](03-pattern) | Вложенные циклы, узор из букв | `letter-pyramid` |
| [04-bits](04-bits) | Битовые операции | `count-zero-bits`, `replace-bit` |
| [05-signals](05-signals) | Массивы: энергия сигнала, поиск пауз | `signal-energy`, `pause-detection` |
| [06-matrices](06-matrices) | Матрицы, определитель, метод Крамера | `matrix-fill`, `solve-linear-system` |
| [07-strings](07-strings) | Строки, частота букв | `letter-frequency` |
| [08-2048](08-2048) | Игра 2048, динамическая память | `game2048` |
| [09-git](09-git) | Лабораторная по Git: ветки, слияния, конфликты | `sort.c`, `mergesort.py` |
| [10-big-numbers](10-big-numbers) | Длинная арифметика, структуры, модули | `bignum` |

В практических работах 0 и 1 у каждого задания есть подробный разбор в
`README.md` соответствующей папки. Для задания с закрашенной фигурой выбран
**вариант 10**: область под параболой `y = 1 - x^2`.

В `10-big-numbers` решается **вариант 30**: число хранится по цифрам в структуре,
есть сложение, вычитание, умножение, деление на короткое число, факториал до
100 и числа Фибоначчи до 1000. Это многофайловый проект со своим `Makefile`,
проверкой файлов и меню; подробности — в
[`10-big-numbers/README.md`](10-big-numbers/README.md). Отдельный репозиторий:
[jopa-aeoaoo/10lab](https://github.com/jopa-aeoaoo/10lab).

Лабораторная по Git лежит в [`09-git`](09-git). Там же отчёт и скриншоты.
Она также выложена отдельным репозиторием:
[jopa-aeoaoo/9lab](https://github.com/jopa-aeoaoo/9lab).

## Как собрать и запустить

Нужны `gcc` и `make`.

Отдельные программы собираются напрямую:

```bash
gcc -std=c11 -Wall -Wextra -pedantic 07-strings/letter-frequency.c -o letter-frequency
./letter-frequency
```

Программам с `math.h` (`task4-sqrt`, `doppler`, `point-in-shape`,
`solve-linear-system`) нужен флаг `-lm`:

```bash
gcc -std=c11 -Wall -Wextra -pedantic 01-conditions/doppler.c -o doppler -lm
./doppler
```

Проект с длинной арифметикой собирается своим `Makefile`:

```bash
cd 10-big-numbers
make          # bin/bignum
make run      # интерактивное меню
make test     # автотесты
make clean    # удалить build/, bin/ и out.txt
```

## Структура

```text
c-practika/
  README.md
  00-output-and-types/   в каждой папке: исходники и README с описанием
  01-conditions/
  02-basics/
  03-pattern/
  04-bits/
  05-signals/
  06-matrices/
  07-strings/
  08-2048/
  09-git/                отчёт по Git и скриншоты
  10-big-numbers/        многофайловый проект со своим Makefile и тестами
```

## Проверка

Все программы собираются с `-Wall -Wextra -pedantic` без предупреждений.
`game2048`, `solve-linear-system`, `letter-frequency`, `signal-energy` и
`pause-detection` дополнительно проверены под AddressSanitizer и UBSan
(ошибок нет).

В `10-big-numbers` есть автоматические тесты:

```bash
cd 10-big-numbers
make test
```

Они проверяют арифметику на маленьких числах, `50!`, `Фибоначчи(100)`, отказ
при делении на ноль, разбор корректных и битых строк, пустой файл, отчёт
`out.txt` и работу меню при неверном вводе.
