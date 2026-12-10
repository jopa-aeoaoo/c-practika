#!/usr/bin/env bash
# Автотесты: запускаем программу с заданным вводом и сравниваем вывод целиком.
# Запуск из корня репозитория: make test   (или: bash tests/run-tests.sh)

cd "$(dirname "$0")/.." || exit 1

pass=0
fail=0

# check <программа> <ввод> <ожидаемый вывод>
check() {
    local prog="$1" input="$2" expected="$3" actual
    actual=$(printf '%b' "$input" | "./build/$prog" 2>&1)
    if [ "$actual" == "$expected" ]; then
        printf 'ok    %s\n' "$prog"
        pass=$((pass + 1))
    else
        printf 'FAIL  %s\n--- ожидалось ---\n%s\n--- получено ---\n%s\n' "$prog" "$expected" "$actual"
        fail=$((fail + 1))
    fi
}

check 01-intro/hello '' 'hello'
check 01-intro/hello-project '' 'Привет, мир!'
check 01-intro/point-in-region '0.6 0.6\n' 'Введите x и y: YES'
check 01-intro/point-in-region '0.1 0.1\n' 'Введите x и y: NO'
check 01-intro/point-in-region '2 2\n'     'Введите x и y: NO'
check 02-basics/reverse-number '12345\n' 'Введите a: Перевернутое a:54321'
check 04-bits/replace-bit '' $'Было y: 20\nСтало y: 21'
check 06-matrices/matrix-fill '' $'1 2 3 4 5 \n2 3 4 5 6 \n3 4 5 6 7 \n4 5 6 7 8 \n5 6 7 8 9 '
check 06-matrices/solve-linear-system '3\n2 3 -1\n4 1 2\n1 -2 3\n5 6 3\n' \
$'Матрица A:\nВектор B:\nx1 = -2.00\nx2 = 4.57\nx3 = 4.71'
check 06-matrices/solve-linear-system '2\n1 2\n2 4\n1 2\n' $'Матрица A:\nВектор B:\nNo solution'
check 07-strings/letter-frequency 'Hello, World! Lorem ipsum\n' \
$'Введите текст: Длина текста: 25\n\nТри самые частые буквы:\nl: 4\no: 3\ne: 2'
check 05-signals/pause-detection '' \
$'Список пауз:\n  пауза 1: начало 0.0 с, длительность 0.4 с\n  пауза 2: начало 0.7 с, длительность 0.3 с\n\nКоличество пауз: 2\nСамая длинная: пауза 1, начало 0.0 с, длительность 0.4 с\n\nОбщее время тишины: 0.7 с из 2.4 с\nДоля тишины: 29.2%'

printf '\nУспешно: %d, провалено: %d\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
