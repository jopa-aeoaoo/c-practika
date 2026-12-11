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

# 00. Вывод на экран и типы данных
check 00-output-and-types/hello '' 'hello, world'
check 00-output-and-types/task1-output '' \
$'|555|\n|        555|\n|555        |\n\nWords:         59\nLetters:     1004\nDigits:         8\n\na = 0.100000; b = 0.200000\na + b = 0.30000000000000004'
check 00-output-and-types/task2-overflow '' \
$'max int: 2147483647\nmax + 1: -2147483648\nunsigned 0 - 1: 4294967295\nmin char: -128\nmin - 1: 127'
check 00-output-and-types/task3-types '' $'? == 63\nr == 114\nb == b'
check 00-output-and-types/task4-sqrt '' 'The square root of 0.5 is 0.707107'

# 01. Условные операторы
check 01-conditions/leap-year '2024\n' 'Enter year: YES'
check 01-conditions/leap-year '1900\n' 'Enter year: NO'
check 01-conditions/leap-year '2000\n' 'Enter year: YES'
check 01-conditions/temperature '36.6c\n' 'Input temperature: Output temperature: 97.9f'
check 01-conditions/temperature '98f\n' 'Input temperature: Output temperature: 36.7c'
check 01-conditions/temperature '36.6a\n' 'Input temperature: Output error'
check 01-conditions/point-in-shape '0 0.5\n' 'Enter x and y: YES'
check 01-conditions/point-in-shape '0.9 0.3\n' 'Enter x and y: NO'
check 01-conditions/point-in-shape '-1 0\n' 'Enter x and y: YES'
check 01-conditions/point-in-shape '1.1 0\n' 'Enter x and y: NO'
check 01-conditions/doppler '90\n' \
$'Enter elevation angle alpha (0..90 degrees): Distance: 600.00 km\nRadial velocity (vr): 0.00 m/s\nTime drift (dT): 0.0000 ns/s\nDoppler shift (fd): 0.0000 kHz\nPROFILE: ZENITH MODE'
check 01-conditions/doppler '27\n' \
$'Enter elevation angle alpha (0..90 degrees): Distance: 1153.74 km\nRadial velocity (vr): 10606.51 m/s\nTime drift (dT): 35379.4971 ns/s\nDoppler shift (fd): 77.1287 kHz\nPROFILE: CRITICAL ERROR'
check 01-conditions/doppler '-86\n' \
$'Enter elevation angle alpha (0..90 degrees): ERROR: angle must be between 0 and 90 degrees.'

# 02. Циклы и цифры числа
check 02-basics/reverse-number '12345\n' 'Введите a: Перевернутое a:54321'
check 02-basics/digit-sum '12345\n' $'Введите целое число: Сумма чисел равна: 15\n '
check 02-basics/powers-of-two '16\n' $'Введите степень 2: -1\n0\n1\n2\n3'

# 03. Узор из букв
check 03-pattern/letter-pyramid '' \
$'          A\n        B A B\n      C B A B C\n    D C B A B C D\n  E D C B A B C D E\nF E D C B A B C D E F'

# 04. Битовые операции
check 04-bits/count-zero-bits '255\n' 'Введите число: 6'
check 04-bits/replace-bit '' $'Было y: 20\nСтало y: 21'

# 05. Массивы
check 05-signals/pause-detection '' \
$'Список пауз:\n  пауза 1: начало 0.0 с, длительность 0.4 с\n  пауза 2: начало 0.7 с, длительность 0.3 с\n\nКоличество пауз: 2\nСамая длинная: пауза 1, начало 0.0 с, длительность 0.4 с\n\nОбщее время тишины: 0.7 с из 2.4 с\nДоля тишины: 29.2%'

# 06. Матрицы
check 06-matrices/matrix-fill '' \
$'1 2 3 4 5 \n2 3 4 5 6 \n3 4 5 6 7 \n4 5 6 7 8 \n5 6 7 8 9 '
check 06-matrices/solve-linear-system '3\n2 3 -1\n4 1 2\n1 -2 3\n5 6 3\n' \
$'Матрица A:\nВектор B:\nx1 = -2.00\nx2 = 4.57\nx3 = 4.71'
check 06-matrices/solve-linear-system '2\n1 2\n2 4\n1 2\n' $'Матрица A:\nВектор B:\nNo solution'

# 07. Строки
check 07-strings/letter-frequency 'Hello, World! Lorem ipsum\n' \
$'Введите текст: Длина текста: 25\n\nТри самые частые буквы:\nl: 4\no: 3\ne: 2'
check 07-strings/letter-frequency '12345 !!!\n' \
$'Введите текст: Длина текста: 9\n\nТри самые частые буквы:'

printf '\nУспешно: %d, провалено: %d\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
