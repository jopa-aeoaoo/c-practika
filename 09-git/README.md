# Практическое задание 9. Git

## Начальная настройка репозитория

Настройка Git перед началом работы:

```bash
git config --global user.name "jopa-aeoaoo"
git config --global user.email "kn1509610@gmail.com"
git config --global core.editor nano
```

Проверка настроек:

```bash
git config --global --list
```

Репозиторий создан на GitHub и склонирован локально:

```bash
git clone https://github.com/jopa-aeoaoo/9lab.git
cd 9lab
```

Внутри репозитория создана папка для этой работы:

```bash
mkdir lab9_git
cd lab9_git
```

> В репозитории главная ветка называется `main`; в задании она называется
> `master`. Это одна и та же ветка, поэтому во всех командах ниже используется
> `main`.

Создан файл `README.md` (этот отчёт), добавлен и закоммичен:

```bash
git add README.md
git commit -m "Add lab9_git README"
git push -u origin main
cd ..
```

![Проверка состояния репозитория](screenshots/01-status.png)

Кадр снят после завершения работы: `git status` показывает чистое рабочее
дерево, а `git log -1` — последний коммит.

---

# Оценка 3

## 1. Текущая ветка: `git status`

```bash
git status
```

Вывод:

```text
On branch main
Your branch is up to date with 'origin/main'.

nothing to commit, working tree clean
```

`git status` показывает:

- текущую ветку (`main`);
- есть ли изменения в рабочем каталоге;
- есть ли файлы в области подготовленных изменений (stage/index).

## 2. История: `git log`

```bash
git log --oneline
```

Вывод:

```text
834e264 Add lab9_git README
```

В самом начале в истории был один коммит — создание README. На скриншоте
`git log --oneline` показан уже после выполнения всех шагов: видно, как история
выросла от первого коммита до полного набора изменений.

![git log](screenshots/02-log.png)

## 3. Файл `sort.c` с функцией сортировки

Создан файл `sort.c`, в нём только функция сортировки (без `main`):

```c
/*
 * sort.c — функция сортировки пузырьком.
 * Практическое задание 9, оценка 3.
 */

void bubble_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }
}
```

## 4. `git status` после создания файла

```bash
git status
```

```text
On branch main
Untracked files:
  (use "git add <file>..." to include in what will be committed)
        lab9_git/sort.c

nothing added to commit but untracked files present
```

Файл **не отслеживается**: Git его видит, но в историю он ещё не попал.

## 5–6. Добавление файла в stage

```bash
git add lab9_git/sort.c
git status
```

```text
On branch main
Changes to be committed:
  (use "git restore --staged <file>..." to unstage)
        new file:   lab9_git/sort.c
```

Теперь файл находится в **индексе** (stage) — он попадёт в следующий коммит.

![stage и коммит sort.c](screenshots/03-sort.png)

![История изменений sort.c](screenshots/03-sort-2.png)

На втором кадре — `git log --oneline -- lab9_git/sort.c`: видно все коммиты,
которые меняли этот файл, от первого (`Add bubble sort function`) до
добавления `main()`.

## 7–8. Первый коммит

```bash
git commit -m "Add bubble sort function"
git status
```

```text
[main 1af94f7] Add bubble sort function
 1 file changed, 16 insertions(+)
 create mode 100644 lab9_git/sort.c

On branch main
nothing to commit, working tree clean
```

После коммита рабочее дерево чистое.

## 9–10. Комментарий в файле

В конец `sort.c` добавлен комментарий:

```c
/* Первое изменение: добавлен комментарий. */
```

```bash
git status
```

```text
Changes not staged for commit:
  (use "git add <file>..." to update what will be committed)
        modified:   lab9_git/sort.c
```

Файл изменён в рабочем каталоге, но изменение ещё не в индексе.

## 11–12. Индексация изменения

```bash
git add lab9_git/sort.c
git status
```

```text
Changes to be committed:
        modified:   lab9_git/sort.c
```

## 13–14. Второе изменение и коммит

В файл добавлен ещё один комментарий:

```c
/* Второе изменение: ещё один комментарий. */
```

После этого выполнен коммит:

```bash
git commit -m "Add first comment to sort.c"
```

Важно: в индекс было добавлено только **первое** изменение, поэтому в коммит попало только оно. Второй комментарий остался в рабочем каталоге.

## 15. `git status` и `git log` после такого коммита

```bash
git status
git log --oneline
```

```text
On branch main
Changes not staged for commit:
        modified:   lab9_git/sort.c

87661cb Add first comment to sort.c
1af94f7 Add bubble sort function
834e264 Add lab9_git README
```

История показывает новый коммит, а `status` — оставшееся незакоммиченное изменение.

## 16. Коммит последнего изменения

```bash
git add lab9_git/sort.c
git commit -m "Add second comment to sort.c"
git status
git log --oneline
```

```text
On branch main
nothing to commit, working tree clean

d86cb41 Add second comment to sort.c
87661cb Add first comment to sort.c
1af94f7 Add bubble sort function
834e264 Add lab9_git README
```

## 17. Отправка на GitHub

```bash
git push -u origin main
```

---

# Оценка 3. Ветки

## 1–2. Создание ветки `mybranch`

```bash
git branch mybranch
git branch
```

```text
* main
  mybranch
```

Звёздочка показывает текущую ветку.

## 3–4. Переключение на `mybranch`

```bash
git switch mybranch
git status
```

```text
On branch mybranch
nothing to commit, working tree clean
```

При переключении меняется только указатель `HEAD` и содержимое рабочего каталога; незакоммиченные изменения Git бы перенёс в новую ветку, но здесь их нет.

## 5. Проверка текущей ветки

```bash
git branch --show-current
```

```text
mybranch
```

![Создание и переключение ветки](screenshots/11-branch-create.png)

На скриншоте видно, как ветка создаётся (`git branch mybranch`), в списке
появляется звёздочка у текущей ветки, затем выполняется переключение
(`git switch mybranch`) и проверка имени текущей ветки.

## 6–7. Файл `file1.txt`

```bash
echo "Никита" > lab9_git/file1.txt
git add lab9_git/file1.txt
git commit -m "Add file1.txt with student name"
```

## 8. История ветки

```bash
git log --oneline --graph
```

```text
* d01d6c9 Add file1.txt with student name
* d86cb41 Add second comment to sort.c
* 87661cb Add first comment to sort.c
* 1af94f7 Add bubble sort function
* 834e264 Add lab9_git README
```

Ветка `mybranch` указывает на новый коммит.

## 9–10. Возврат в `main`

```bash
git switch main
git log --oneline --graph
```

```text
* d86cb41 Add second comment to sort.c
* 87661cb Add first comment to sort.c
* 1af94f7 Add bubble sort function
* 834e264 Add lab9_git README
```

Коммита с `file1.txt` здесь нет — он остался в `mybranch`. Ветки разошлись.

## 11. Новый файл в `main`

```bash
echo "Второй файл: создан в главной ветке." > lab9_git/file2.txt
git add lab9_git/file2.txt
git commit -m "Add file2.txt in main branch"
```

## 12. История всех веток

```bash
git log --oneline --graph --all
```

```text
* 295c1f3 Add file2.txt in main branch
| * d01d6c9 Add file1.txt with student name
|/
* d86cb41 Add second comment to sort.c
* 87661cb Add first comment to sort.c
* 1af94f7 Add bubble sort function
* 834e264 Add lab9_git README
```

Видно, что у веток разные коммиты после общего предка.

![История всех веток](screenshots/12-log-graph.png)

На скриншоте — `git log --oneline --graph --all`: видно, что после общего
коммита история расходится на две линии (`main` и `mybranch`), а затем
каждая ветка продолжается своим коммитом.

## 13–14. Переключение обратно на `mybranch`

```bash
git switch mybranch
ls
```

`file2.txt` в этой ветке отсутствует: файл существует только в `main`.

## 15. Сравнение веток

```bash
git diff --stat mybranch main
git diff mybranch main -- lab9_git/file2.txt
```

Первая команда показывает, какие файлы отличаются, вторая — конкретную
разницу по `file2.txt`:

```diff
diff --git a/lab9_git/file2.txt b/lab9_git/file2.txt
new file mode 100644
index 0000000..4b2fc54
--- /dev/null
+++ b/lab9_git/file2.txt
@@ -0,0 +1 @@
+Второй файл: создан в главной ветке.
```

![Сравнение веток](screenshots/05-files.png)

## 16. Документ со скриншотами в `mybranch`

Создан файл `screenshots.md` с описанием скриншотов:

```bash
git add lab9_git/screenshots.md
git commit -m "Add screenshots document to mybranch"
git push -u origin mybranch
```

## 17. Проверка на GitHub

На GitHub появились две ветки: `main` и `mybranch`. Изменения `main` тоже отправлены:

```bash
git switch main
git push -u origin main
```

Все ветки сразу отправляются командой:

```bash
git push -u origin --all
```

![Отправка веток на GitHub](screenshots/13-push.png)

На скриншоте — вывод `git push -u origin --all`: Git создаёт удалённые ветки
и связывает их с локальными (`branch 'mybranch' set up to track
'origin/mybranch'`).

![Ветки на GitHub](screenshots/04-branches.png)

Страница GitHub подтверждает, что обе ветки действительно появились
в удалённом репозитории.

---

# Оценка 4

## 1. Переключение на `mybranch`

```bash
git switch mybranch
```

В этой ветке уже есть `sort.c` из предыдущих шагов.

## 2–3. Добавление `main()` и `git diff`

Файл `sort.c` перезаписан: добавлен `main()`, массив и вызов сортировки.

```bash
git diff
```

Фрагмент вывода (добавление `main()`):

```diff
@@ -16,6 +18,16 @@ void bubble_sort(int *a, int n)
     }
 }
 
+int main(void)
+{
+    int a[] = {4, 2, 0, 7, 1};
+    int n = (int)(sizeof(a) / sizeof(a[0]));
+
+    bubble_sort(a, n);
+
+    for (int i = 0; i < n; i++)
+        printf("%d ", a[i]);
+    printf("\n");
+
+    return 0;
+}
```

`git diff` показывает разницу между **рабочим каталогом** и **индексом**.

## 4. `git diff --staged`

```bash
git diff --staged
```

Вывод пустой: изменения ещё не добавлены в индекс.

## 5–7. Индексация и просмотр diff

```bash
git add lab9_git/sort.c
git diff
git diff --staged
```

После `git add`:

- `git diff` — пусто, потому что рабочее дерево совпадает с индексом;
- `git diff --staged` — показывает изменения, которые попадут в коммит.

![git diff и git diff --staged](screenshots/06-diff-staged.png)

## 8–11. Удаление числа и объяснение

Из массива удалено число `1`:

```c
int a[] = {4, 2, 0, 7};
```

```bash
git diff
git diff --staged
```

- `git diff` показывает **только удаление** числа `1`: это разница между рабочим каталогом и индексом.
- `git diff --staged` показывает **версию из индекса**, где число `1` ещё есть.

То есть в индексе и в рабочем каталоге лежат разные версии файла.

## 12–14. `git status` и отмена индексации

```bash
git status
```

```text
Changes to be committed:
        modified:   lab9_git/sort.c

Changes not staged for commit:
        modified:   lab9_git/sort.c
```

Файл показан дважды: один раз — версия в индексе, второй — версия в рабочем каталоге.

```bash
git restore --staged lab9_git/sort.c
git status
```

После этого файл снова только в «Changes not staged for commit». Индексация отменена, сами изменения в файле сохранены.

![Отмена индексации](screenshots/14-restore-staged.png)

На скриншоте — `git status`, где `sort.c` показан дважды (в индексе и в
рабочем каталоге), затем `git restore --staged sort.c` и повторный `git status`,
в котором файл остался только как «изменённый, но не подготовленный».

## 15–16. Коммит

```bash
git add lab9_git/sort.c
git commit -m "Add main to sort.c"
git log --oneline
```

## 17–19. Добавление `printf` и `status`

В `main()` добавлена строка:

```c
printf("hello git\n");
```

```bash
cat lab9_git/sort.c
git status
```

`git status` показывает `modified: lab9_git/sort.c`.

## 20–22. Отмена изменений в рабочем каталоге

```bash
git restore lab9_git/sort.c
cat lab9_git/sort.c
git status
```

`git restore lab9_git/sort.c` **отбрасывает** изменения в рабочем каталоге и возвращает версию из индекса. Строка `printf("hello git\n");` исчезает, `status` снова чистый.

## 23. Отправка ветки

```bash
git push -u origin mybranch
```

---

# Оценка 4. Ветки и fast-forward merge

## 1–2. Файл `greeting.txt`

```bash
git switch main
touch lab9_git/greeting.txt
git add lab9_git/greeting.txt
git commit -m "Add file greeting.txt"

echo "hello" > lab9_git/greeting.txt
git add lab9_git/greeting.txt
git commit -m "Add content to greeting.txt"
```

## 3–5. Ветка `feature/uppercase`

```bash
git branch feature/uppercase
git switch feature/uppercase
git status
```

```text
On branch feature/uppercase
nothing to commit, working tree clean
```

## 6–7. Верхний регистр и коммит

```bash
echo "HELLO" > lab9_git/greeting.txt
git add lab9_git/greeting.txt
git commit -m "Uppercase greeting"
```

## 8–9. Ветки и история

```bash
git branch
git log --oneline --graph --all
```

```text
  feature/uppercase
* main

* eba2af5 Uppercase greeting
* 441d205 Add content to greeting.txt
* e759bde Add file greeting.txt
...
```

## 10–12. Возврат в `main` и сравнение

```bash
git switch main
cat lab9_git/greeting.txt
```

```text
hello
```

```bash
git diff main feature/uppercase
```

```diff
-hello
+HELLO
```

## 13–14. Слияние fast-forward

```bash
git merge feature/uppercase
cat lab9_git/greeting.txt
```

```text
Updating 441d205..eba2af5
Fast-forward
 greeting.txt | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)

HELLO
```

![Fast-forward слияние](screenshots/07-ff-merge.png)

Fast-forward возможен потому, что `main` не менялся после создания ветки: Git просто передвигает указатель вперёд.

## 15. Удаление ветки

```bash
git branch -d feature/uppercase
```

## 16–17. Слияние `mybranch` в `main`

```bash
git merge mybranch
git log --oneline --graph --all
```

Так как `main` и `mybranch` разошлись, создаётся **merge-коммит**:

```text
*   6ea8c89 Merge branch 'mybranch'
|\
| * b2b78a0 Add main to sort.c
| * 930b7a8 Add screenshots document to mybranch
| * d01d6c9 Add file1.txt with student name
* | eba2af5 Uppercase greeting
...
```

![Слияние mybranch](screenshots/15-merge-commit.png)

На скриншоте — вывод `git merge mybranch` и `git log --oneline --graph --all`.
Видно, что Git не смог сделать fast-forward и создал отдельный merge-коммит
`Merge branch 'mybranch'`, у которого две родительские ветки.

![Сообщение merge-коммита](screenshots/15-merge-message.png)

Перед созданием merge-коммита Git сам готовит текст сообщения в файле
`.git/MERGE_MSG`. На скриншоте этот файл открыт в редакторе `nano`; при
желании сообщение можно изменить, а после сохранения и закрытия редактора
слияние завершится коммитом с этим текстом.

## 18–19. Отправка

```bash
git push -u origin main
```

Документ с результатами (`README.md` и `screenshots.md`) также отправлен на GitHub.

---

# Оценка 5. Конфликт в `file.txt`

## 1–3. Ветка `branch1`

```bash
git switch -c branch1
echo "This is a relevant fact" > lab9_git/file.txt
git add lab9_git/file.txt
git commit -m "Add relevant fact in branch1"
```

## 4–5. Другой текст в `main`

```bash
git switch main
echo "This is an indispensable truth!" > lab9_git/file.txt
git add lab9_git/file.txt
git commit -m "Add indispensable truth in master"
```

## 6. История

```bash
git log --oneline --graph --all
```

```text
* 82937ee Add indispensable truth in master
| * 2655141 Add relevant fact in branch1
|/
* 6ea8c89 Merge branch 'mybranch'
...
```

## 7–8. Слияние и конфликт

```bash
git merge branch1
git status
```

```text
Auto-merging lab9_git/file.txt
CONFLICT (content): Merge conflict in lab9_git/file.txt
Automatic merge failed; fix conflicts and then commit the result.

Unmerged paths:
  (use "git add <file>..." to mark resolution)
        both modified:   lab9_git/file.txt
```

## 9. Содержимое файла с маркерами

```bash
cat lab9_git/file.txt
```

```text
<<<<<<< HEAD
This is an indispensable truth!
=======
This is a relevant fact
>>>>>>> branch1
```

- `<<<<<<< HEAD` — версия текущей ветки (`main`);
- `=======` — разделитель;
- `>>>>>>> branch1` — версия сливаемой ветки.

Конфликт разрешён вручную: оставлены оба факта.

```text
This is a relevant fact
This is an indispensable truth!
```

```bash
git add lab9_git/file.txt
git commit -m "Merge branch1: resolve conflict in file.txt"
```

## 10–11. История и отправка

```bash
git log --oneline --graph
git push origin main
```

![Конфликт в file.txt](screenshots/08-conflict-file.png)

---

# Оценка 5. Конфликт в `mergesort.py`

## 1–2. Базовый файл

```bash
cat > lab9_git/mergesort.py <<'EOF'
def merge_sort(m):
    """Sort list m, using merge sort"""
    return m.sort()  # TODO: Replace with actual implementation
EOF

git add lab9_git/mergesort.py
git commit -m "Add mergesort.py base"
```

## 3–5. Ветка `Mergesort-Impl` и righty-версия

```bash
git switch -c Mergesort-Impl
```

Содержимое `mergesort.py` заменено на код из `righty.py` (функции `merge_sort2` и `merge_sort4`).

```bash
git add lab9_git/mergesort.py
git commit -m "Implement merge sort (righty version)"
```

## 6–7. lefty-версия в `main`

```bash
git switch main
```

Содержимое заменено на код из `lefty.py`.

```bash
git add lab9_git/mergesort.py
git commit -m "Implement merge sort (lefty version)"
```

## 8–9. История и ветки

```bash
git log --oneline --graph --all
git branch
```

```text
* 2fab0ca Implement merge sort (lefty version)
| * 9a93537 Implement merge sort (righty version)
|/
* 6546852 Add mergesort.py base

  Mergesort-Impl
* main
```

## 10. Слияние и конфликт

```bash
git merge Mergesort-Impl
```

```text
CONFLICT (content): Merge conflict in lab9_git/mergesort.py
Automatic merge failed; fix conflicts and then commit the result.
```

Конфликт возник потому, что обе ветки меняли одни и те же функции
`merge_sort2` и `merge_sort4` относительно общего предка.

## 11. Разрешение конфликта

В файле оставлена рабочая версия обеих функций, добавлен блок для проверки:

```python
if __name__ == "__main__":
    print(merge_sort2([3, 1, 2]))
    print(merge_sort4([4, 2, 0, 7, 1, 3]))
```

Проверка:

```bash
python3 lab9_git/mergesort.py
```

```text
[1, 2, 3]
[0, 1, 2, 3, 4, 7]
```

![Проверка mergesort.py](screenshots/16-mergesort-run.png)

На скриншоте — запуск `python3 mergesort.py` после разрешения конфликта.
Обе функции работают: `merge_sort2` сортирует `[3, 1, 2]` в `[1, 2, 3]`,
а `merge_sort4` — `[4, 2, 0, 7, 1, 3]` в `[0, 1, 2, 3, 4, 7]`.
Это доказывает, что в файле не осталось маркеров конфликта и код корректный.

Фиксация разрешения конфликта:

```bash
git add lab9_git/mergesort.py
git commit -m "Merge Mergesort-Impl: resolve conflict in mergesort.py"
```

## 12. Итоговая история и отправка

```bash
git log --oneline --graph --all
git push origin main
git push origin --all
```

![Конфликт в mergesort.py](screenshots/09-conflict-mergesort.png)

---

# Итоговая история

Итоговая история:

```bash
git log --oneline --graph --all
```

```text
* 2014529 Document all lab steps in README
*   6b3313b Merge Mergesort-Impl: resolve conflict in mergesort.py
|\
| * 9a93537 Implement merge sort (righty version)
* | 2fab0ca Implement merge sort (lefty version)
|/
* 6546852 Add mergesort.py base
*   de1066d Merge branch1: resolve conflict in file.txt
|\
| * 2655141 Add relevant fact in branch1
* | 82937ee Add indispensable truth in master
|/
*   6ea8c89 Merge branch 'mybranch'
|\
| * b2b78a0 Add main to sort.c
| * 930b7a8 Add screenshots document to mybranch
| * d01d6c9 Add file1.txt with student name
* | eba2af5 Uppercase greeting
* | 441d205 Add content to greeting.txt
* | e759bde Add file greeting.txt
* | 295c1f3 Add file2.txt in main branch
|/
* d86cb41 Add second comment to sort.c
* 87661cb Add first comment to sort.c
* 1af94f7 Add bubble sort function
* 834e264 Add lab9_git README
```

![Итоговая история](screenshots/10-final-log.png)

---

# Список скриншотов

| Файл | Что должно быть видно |
|------|-----------------------|
| `screenshots/01-status.png` | итоговый `git status` и последний коммит |
| `screenshots/02-log.png` | полный `git log --oneline` |
| `screenshots/03-sort.png` | `sort.c`, `git status`, изменения файла |
| `screenshots/03-sort-2.png` | `git log --oneline -- lab9_git/sort.c` — история файла |
| `screenshots/04-branches.png` | страница GitHub с ветками после `git push --all` |
| `screenshots/05-files.png` | `file1.txt`, `file2.txt`, `git diff --stat mybranch main`, diff по `file2.txt` |
| `screenshots/06-diff-staged.png` | `git diff`, `git add`, `git diff --staged`, `git restore` |
| `screenshots/07-ff-merge.png` | fast-forward merge и `cat greeting.txt` |
| `screenshots/08-conflict-file.png` | конфликт в `file.txt`, маркеры и разрешение |
| `screenshots/09-conflict-mergesort.png` | конфликт в `mergesort.py`, маркеры и разрешение |
| `screenshots/10-final-log.png` | итоговый `git log --oneline --graph --all` |
| `screenshots/11-branch-create.png` | `git branch mybranch`, `git branch`, `git switch mybranch`, `git branch --show-current` |
| `screenshots/12-log-graph.png` | `git log --oneline --graph --all` — история разошлась на две ветки |
| `screenshots/13-push.png` | `git push -u origin --all` |
| `screenshots/14-restore-staged.png` | `git restore --staged lab9_git/sort.c` и `git status` |
| `screenshots/15-merge-commit.png` | `git merge mybranch` и merge-коммит `Merge branch 'mybranch'` |
| `screenshots/15-merge-message.png` | файл `.git/MERGE_MSG` с текстом сообщения merge-коммита |
| `screenshots/16-mergesort-run.png` | `python3 lab9_git/mergesort.py` → `[1, 2, 3]` и `[0, 1, 2, 3, 4, 7]` |

Всего 18 кадров (у шагов 3 и 15 — по два скриншота). Каждый покрывает один
логический шаг задания; на скриншоте должны быть видны и сама команда,
и её вывод.

---

# Вывод

В ходе работы были освоены:

- основные команды `git status`, `git add`, `git commit`, `git log`;
- работа с индексом и различия между `git diff` и `git diff --staged`;
- создание, переключение, сравнение и удаление веток;
- fast-forward и обычное слияние с merge-коммитом;
- разрешение конфликтов слияния вручную;
- отправка изменений и веток на GitHub.

Все действия выполнены в репозитории `9lab`; файлы работы, отчёт и скриншоты лежат в папке `lab9_git`.
