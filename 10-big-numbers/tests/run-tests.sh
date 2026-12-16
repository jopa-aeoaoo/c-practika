#!/usr/bin/env bash
set -u

cd "$(dirname "$0")/.."

pass=0
fail=0

ok() {
    pass=$((pass + 1))
    printf '  [ OK ] %s\n' "$1"
}

bad() {
    fail=$((fail + 1))
    printf '  [FAIL] %s\n' "$1"
}

check_contains() {
    local name=$1
    local pattern=$2
    local file=$3
    if grep -qF -- "$pattern" "$file"; then
        ok "$name"
    else
        bad "$name (не найдено: $pattern)"
    fi
}

echo "Сборка проекта"
if make -s all; then
    ok "make all"
else
    bad "make all"
    exit 1
fi

echo
echo "Проверка арифметики"
if ./bin/bignum --selftest; then
    ok "--selftest"
else
    bad "--selftest"
fi

tmpdir=$(mktemp -d)
trap 'rm -rf "$tmpdir"' EXIT

echo
echo "Проверка чтения файлов"

printf '123\n-456\n0\n' > "$tmpdir/good.txt"
if output=$(./bin/bignum --validate "$tmpdir/good.txt" 2>&1); then
    if printf '%s' "$output" | grep -q 'чисел: 3'; then
        ok "корректный файл"
    else
        bad "корректный файл: неверное количество чисел"
    fi
else
    bad "корректный файл был отклонён"
fi

: > "$tmpdir/empty.txt"
if ./bin/bignum --validate "$tmpdir/empty.txt" >/dev/null 2>&1; then
    bad "пустой файл должен быть отклонён"
else
    ok "пустой файл отклонён"
fi

printf '123\n12x\n456\n' > "$tmpdir/broken.txt"
if output=$(./bin/bignum --validate "$tmpdir/broken.txt" 2>&1); then
    bad "битая строка должна быть отклонена"
else
    if printf '%s' "$output" | grep -q 'строка 2'; then
        ok "битая строка отклонена с номером строки"
    else
        bad "битая строка: нет номера строки"
    fi
fi

printf '123\n12 34\n' > "$tmpdir/spaces.txt"
if ./bin/bignum --validate "$tmpdir/spaces.txt" >/dev/null 2>&1; then
    bad "число с пробелом внутри должно быть отклонено"
else
    ok "число с пробелом внутри отклонено"
fi

echo
echo "Проверка демонстрации и отчёта"

if ./bin/bignum --demo "$tmpdir/out.txt" > "$tmpdir/demo.log" 2>&1; then
    ok "--demo завершился успешно"
else
    bad "--demo завершился с ошибкой"
fi

check_contains "демонстрация: 50!" "50! = 30414093201713378043612608166064768844377641568960512000000000000" "$tmpdir/demo.log"
check_contains "демонстрация: Фибоначчи(100)" "Фибоначчи(100) = 354224848179261915075" "$tmpdir/demo.log"

if [ -f "$tmpdir/out.txt" ]; then
    ok "файл отчёта создан"
    check_contains "отчёт: заголовок" "ОТЧЁТ: БОЛЬШИЕ ЧИСЛА" "$tmpdir/out.txt"
    check_contains "отчёт: факториал" "50! = 30414093201713378043612608166064768844377641568960512000000000000" "$tmpdir/out.txt"
else
    bad "файл отчёта не создан"
fi

echo
echo "Проверка интерактивного меню"

if printf '1\n0\n' | ./bin/bignum --numbers data/numbers.txt > "$tmpdir/menu.log" 2>&1; then
    check_contains "меню: список чисел" "12345678901234567890" "$tmpdir/menu.log"
else
    bad "меню завершилось с ошибкой"
fi

if printf 'abc\n99\n1\n0\n' | ./bin/bignum --numbers data/numbers.txt > "$tmpdir/menu-bad.log" 2>&1; then
    check_contains "меню: ошибка ввода" "это не целое число" "$tmpdir/menu-bad.log"
else
    bad "меню не пережило неверный ввод"
fi

echo
echo "Итог: $pass успешно, $fail с ошибками"
[ "$fail" -eq 0 ]
