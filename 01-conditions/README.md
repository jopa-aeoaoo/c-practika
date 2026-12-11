# 01. Условные операторы

Практическое задание 1: `if`, `else if`, сравнение чисел и логические условия.
Выполнены все уровни — на 3, 4 и 5. Для задания с фигурой выбран **вариант 10**.

## Программы

| Файл | Уровень | Задание |
|------|---------|---------|
| `leap-year.c` | 3 | високосный год: `YES` или `NO` |
| `temperature.c` | 4 | перевод °C ↔ °F по символу `c`/`f` |
| `point-in-shape.c` | 5 | попадание точки в закрашенную фигуру, вариант 10 |
| `doppler.c` | 5 (+ балл) | профиль связи с МКС по эффекту Доплера |

Сборка:

```bash
gcc -std=c11 -Wall -Wextra -pedantic leap-year.c -o leap-year
gcc -std=c11 -Wall -Wextra -pedantic temperature.c -o temperature
gcc -std=c11 -Wall -Wextra -pedantic point-in-shape.c -o point-in-shape
gcc -std=c11 -Wall -Wextra -pedantic doppler.c -o doppler -lm
```

`doppler.c` использует `sin`, `cos` и `sqrt`, поэтому при сборке нужен `-lm`.

---

## Оценка 3. `leap-year.c`

Правило из задания записывается одним условием:

```c
if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
    printf("YES\n");
else
    printf("NO\n");
```

Читается так: год високосный, если он делится на 400 **или** делится на 4,
но не делится на 100. Проверка на 400 стоит первой и «перекрывает» проверку
на 100, поэтому 2000 — високосный, а 1900 — нет.

Примеры:

```text
Enter year: 2024   →  YES
Enter year: 1900   →  NO
Enter year: 2000   →  YES
Enter year: 2023   →  NO
```

## Оценка 4. `temperature.c`

Пользователь вводит число и букву: `36.6c` или `98f`. Регистр буквы не важен.

```c
if (unit == 'c' || unit == 'C') {
    double fahrenheit = temperature * 9.0 / 5.0 + 32.0;
    printf("Output temperature: %.1ff\n", fahrenheit);
} else if (unit == 'f' || unit == 'F') {
    double celsius = (temperature - 32.0) * 5.0 / 9.0;
    printf("Output temperature: %.1fc\n", celsius);
} else {
    printf("Output error\n");
}
```

Формулы:

- `F = C * 9 / 5 + 32`;
- `C = (F - 32) * 5 / 9`.

Дробные числа важны: при делении `9 / 5` на целых получилось бы `1`, поэтому
записано `9.0 / 5.0`. `%.1f` оставляет один знак после точки, как в примере.

Примеры:

```text
Input temperature: 36.6c
Output temperature: 97.9f

Input temperature: 98f
Output temperature: 36.7c

Input temperature: 36.6a
Output error
```

> В PDF в примере для `36.6c` напечатано `96.8f`, но по формуле получается
> `97.88…`, то есть `97.9f`. Это опечатка в примере; программа считает
> по правильной формуле. Второй пример (`98f → 36.7c`) сходится.

## Оценка 5. `point-in-shape.c` — вариант 10

Вариант 10 — область под параболой `y = 1 - x^2` между `x = -1` и `x = 1`,
ограниченная снизу осью `X` (то есть `y = 0`).

Точка принадлежит фигуре, если выполняются три условия одновременно:

```c
x >= -1.0 && x <= 1.0            /* точка внутри полосы по X */
&& y >= 0.0                      /* не ниже оси X */
&& y <= 1.0 - x * x              /* не выше параболы */
```

Границы включаются: точка на параболе или на оси `X` тоже считается
принадлежащей закрашенной части.

```c
if (x >= -1.0 && x <= 1.0 && y >= 0.0 && y <= 1.0 - x * x)
    printf("YES\n");
else
    printf("NO\n");
```

Примеры:

```text
Enter x and y: 0 0.5    →  YES
Enter x and y: 0 1      →  YES   (на параболе)
Enter x and y: -1 0     →  YES   (на границе)
Enter x and y: 0.9 0.3  →  NO    (выше параболы: 1 - 0.81 = 0.19)
Enter x and y: 1.1 0    →  NO    (правее полосы)
```

## Оценка 5 (+ балл). `doppler.c`

Программа считает искажения сигнала со спутника на орбите высотой `H = 600 км`,
который летит со скоростью `vsat = 7.56 км/с`; радиус Земли `Re = 6371 км`.
Вход — угол `α` от вертикали в градусах, `0…90`.

Сначала градусы переводятся в радианы, потому что `sin` и `cos` работают
с радианами:

```c
double rad = alpha * pi / 180.0;
double s = sin(rad);
double c = cos(rad);
```

Затем по формулам из задания:

```c
/* 1. Дистанция до спутника, км */
double distance = sqrt(Re * Re * s * s + 2 * Re * H + H * H) - Re * s;

/* 2. Радиальная скорость, м/с */
double vr = vsat * (Re * c) / (Re * s + distance);
double vr_ms = vr * 1000.0;

/* 3. Дрейф времени, нс/с */
double drift = (vr_ms / (c_light * 1000.0)) * 1e9;

/* 4. Доплеровский сдвиг, кГц */
double beta = vr_ms / (c_light * 1000.0);
double fd = (f0 * sqrt((1 + beta) / (1 - beta)) - f0) / 1000.0;
```

Профили выбираются сверху вниз, как в задании:

```c
if ((fd > 42.0 || drift > 18.0) && distance > 1000.0)
    printf("PROFILE: CRITICAL ERROR\n");
else if (fd > 25.0 && drift > 10.0)
    printf("PROFILE: HIGH DYNAMIC MODE\n");
else if (fd > 3.0 || fabs(drift) > 1.0)
    printf("PROFILE: NORMAL ACCELERATION\n");
else
    printf("PROFILE: ZENITH MODE\n");
```

Порядок важен: если первое условие выполнилось, остальные уже не проверяются.
`fabs` — модуль числа, он нужен в последнем условии (`|ΔT| > 1.0`).

Примеры (совпадают с PDF):

```text
alpha = 90 → Distance: 600.00 km,    fd: 0.0000 kHz,    ZENITH MODE
alpha = 70 → Distance: 634.91 km,    fd: 18.0905 kHz,   NORMAL ACCELERATION
alpha = 45 → Distance: 814.80 km,    fd: 46.5545 kHz,   HIGH DYNAMIC MODE
alpha = 27 → Distance: 1153.74 km,   fd: 77.1287 kHz,   CRITICAL ERROR
alpha = -86 → ERROR: angle must be between 0 and 90 degrees.
```

> В тексте задания в одном месте указано `21.8·10^9 Гц`, но все примеры на
> следующей странице посчитаны для `f0 = 2.18·10^9 Гц`. Программа использует
> `2.18e9`, чтобы её вывод совпадал с примерами.
