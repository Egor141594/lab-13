#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <windows.h>

void variants(wchar_t *a, int n)
{
    wchar_t b[100];
    for (int k = 1; k <= 12; k++) {
        int j = 0;
        for (int i = 0; i < n; i++) {
            wchar_t c = a[i];
            switch (k) {
            case 1:
                if (i == n-1) b[j++] = c;
                break;
            case 2:
                c = i == 0 ? towlower(c) : towupper(c);
                break;
            case 3:
                if (n > 1 && i < 2) c = a[1-i];
                break;
            case 4:
                if (i == n-1) b[j++] = L'_';
                break;
            case 5:
                c = i == 0 ? towupper(a[n-1]) : towlower(a[n-1-i]);
                break;
            case 6:
                if (i == 1) continue;
                break;
            case 7:
                c = i < n/2 ? towlower(c) : towupper(c);
                break;
            case 8:
                if (i >= 3) continue;
                break;
            case 9:
                if (i) b[j++] = L' ';
                break;
            case 10:
                if (towlower(c) == L'а' || towlower(c) == L'a') c = L'@';
                break;
            case 11:
                if (i == n-2) c = L'-';
                break;
            case 12:
                if (iswupper(c)) {
                    b[j++] = c;
                    b[j++] = c;
                }
            }
            b[j++] = c;
        }
        b[j] = 0;
        printf("%2d. Привет, %ls%s!\n", k, b, k == 8 ? "..." : "");
    }
}

int main(void)
{
    wchar_t name[32], s[512];
    char line[2048];
    int i, n, a, b, c, d;
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    puts("Введите имя (до 31 буквы)");
    if (!fgets(line, sizeof line, stdin)) return 1;
    line[strcspn(line, "\r\n")] = 0;
    n = MultiByteToWideChar(CP_UTF8, 0, line, -1, name, 32) - 1;
    if (n < 1) return 1;
    printf("Привет, %ls!\n", name);
    printf("Привет, ");
    for (i = 0; i < n; i++) printf("%lc", towupper(name[i]));
    for (i = 8+n; i < 40; i++) putchar('!');
    puts("\nОбработка имени");
    variants(name,n);
    puts("Вариант 23. Введите строку для обмена первого и последнего слова");
    if (!fgets(line, sizeof line, stdin)) return 1;
    line[strcspn(line, "\r\n")] = 0;
    if (!MultiByteToWideChar(CP_UTF8, 0, line, -1, s, 512)) return 1;
    a = 0;
    while (s[a] && !iswalnum(s[a])) a++;
    b = a;
    while (iswalnum(s[b])) b++;
    d = (int)wcslen(s);
    while (d > b && !iswalnum(s[d-1])) d--;
    c = d;
    while (c > b && iswalnum(s[c-1])) c--;
    if (d == b) puts(line);
    else {
        for (i = 0; i < a; i++) printf("%lc", s[i]);
        for (i = c; i < d; i++) printf("%lc", s[i]);
        for (i = b; i < c; i++) printf("%lc", s[i]);
        for (i = a; i < b; i++) printf("%lc", s[i]);
        printf("%ls\n", s+d);
    }
    return 0;
}
