#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <windows.h>

int main(void)
{
    wchar_t name[32], s[512];
    char line[2048];
    int i, n, a, b, c, d;
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    puts("Name:");
    if (!fgets(line, sizeof line, stdin)) return 1;
    line[strcspn(line, "\r\n")] = 0;
    n = MultiByteToWideChar(CP_UTF8, 0, line, -1, name, 32) - 1;
    if (n < 1) return 1;
    printf("Привет, %ls!\n", name);
    for (i = 0; i < n; i++) name[i] = towupper(name[i]);
    printf("Привет, %ls", name);
    for (i = 8+n; i < 40; i++) putchar('!');
    printf("\nПривет, ");
    for (i = n-1; i >= 0; i--)
        printf("%lc", i == n-1 ? name[i] : towlower(name[i]));
    puts("!");

    puts("Text:");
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
