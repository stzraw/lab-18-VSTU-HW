#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <time.h>

#define MAXSOTR 10
#define WINW 80
#define WINH 10

typedef struct
{
    float x;
    float y;
    char name;
} Point;

typedef struct
{
    char fam[30];
    char imya[30];
    char otch[30];
    char dolzh[40];
    float zarplata;
    int den;
    int mes;
    int god;
} Sotrudnik;

float dist(Point z, Point w);
Point seredina(Point z, Point w);
int chetvert(Point z);
int centerline(char res[], const char text[]);
int checkdata(int d, int m, int y, int tekyear);
float sredzp(Sotrudnik *arr, int n);
int vozrast(Sotrudnik s, int ty, int tm, int td);

int main()
{
    int choice, i, n, found, q, ty, tm, td, age;
    Point p1, p2, mid;

    time_t t;
    struct tm *mytime;
    char msg1[120], msg2[120], line1[200], line2[200], border[WINW + 1];
    const char *mesnames[12] = {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"
    };

    Sotrudnik one;
    Sotrudnik staff[MAXSOTR];
    float avg;

    setlocale(LC_ALL, ".UTF8");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА №18 (СТРУКТУРЫ) =====\n");
        printf("1 - Задание 1 (Точки на плоскости)\n");
        printf("2 - Задание 2 (Текущее время, п.3 и окно 80x10)\n");
        printf("3 - Задание 3 (Одна структура «Сотрудник»)\n");
        printf("4 - ДЗ / Вариант 3 (Массив сотрудников: ЗП > средней и возраст < 30)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 0;
        }

        switch (choice)
        {
            case 1:
                printf("\nВведите первую точку (имя x y): ");
                if (scanf(" %c %f %f", &p1.name, &p1.x, &p1.y) != 3)
                {
                    printf("Ошибка ввода первой точки.\n");
                    break;
                }
                printf("Введите вторую точку (имя x y): ");
                if (scanf(" %c %f %f", &p2.name, &p2.x, &p2.y) != 3)
                {
                    printf("Ошибка ввода второй точки.\n");
                    break;
                }

                q = chetvert(p1);
                printf("\nТочка %c (%.1f, %.1f): ", p1.name, p1.x, p1.y);
                printf((q == 0) ? "на оси координат\n" : "четверть %d\n", q);

                q = chetvert(p2);
                printf("Точка %c (%.1f, %.1f): ", p2.name, p2.x, p2.y);
                printf((q == 0) ? "на оси координат\n" : "четверть %d\n", q);

                printf("Расстояние между точками: %.2f\n", dist(p1, p2));
                mid = seredina(p1, p2);
                printf("Середина отрезка: point %c (%.1f, %.1f)\n", mid.name, mid.x, mid.y);
                break;

            case 2:
                t = time(NULL);
                mytime = localtime(&t);
                if (mytime == NULL)
                {
                    printf("Не удалось получить системное время.\n");
                    break;
                }

                sprintf(msg1, " Московское время %02d:%02d:%02d ",
                        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
                sprintf(msg2, " Сегодня %d %s ",
                        mytime->tm_mday, mesnames[mytime->tm_mon]);

                for (i = 0; i < WINW; i++)
                {
                    border[i] = '*';
                }
                border[WINW] = '\0';

                if (centerline(line1, msg1) == 0 || centerline(line2, msg2) == 0)
                {
                    printf("Сообщение слишком длинное для окна.\n");
                    break;
                }

                printf("\n");
                for (i = 1; i <= WINH; i++)
                {
                    if (i == 4)
                    {
                        printf("%s\n", line1);
                    }
                    else if (i == 6)
                    {
                        printf("%s\n", line2);
                    }
                    else
                    {
                        printf("%s\n", border);
                    }
                }
                break;

            case 3:
                t = time(NULL);
                mytime = localtime(&t);
                if (mytime == NULL)
                {
                    printf("Не удалось определить текущую дату.\n");
                    break;
                }
                ty = mytime->tm_year + 1900;

                printf("\nВведите ФИО сотрудника: ");
                if (scanf("%29s %29s %29s", one.fam, one.imya, one.otch) != 3)
                {
                    printf("Ошибка ввода ФИО.\n");
                    break;
                }
                printf("Введите должность: ");
                if (scanf(" %39[^\n]", one.dolzh) != 1)
                {
                    printf("Ошибка ввода должности.\n");
                    break;
                }
                printf("Введите зарплату: ");
                if (scanf("%f", &one.zarplata) != 1 || one.zarplata < 0.0f)
                {
                    printf("Ошибка ввода зарплаты.\n");
                    break;
                }
                printf("Введите дату рождения (день месяц год): ");
                if (scanf("%d %d %d", &one.den, &one.mes, &one.god) != 3 ||
                    checkdata(one.den, one.mes, one.god, ty) == 0)
                {
                    printf("Некорректная дата рождения.\n");
                    break;
                }

                printf("\n--- Карточка сотрудника ---\n");
                printf("ФИО: %s %s %s\n", one.fam, one.imya, one.otch);
                printf("Должность: %s\n", one.dolzh);
                printf("Зарплата: %.2f\n", one.zarplata);
                printf("Дата рождения: %02d.%02d.%04d\n", one.den, one.mes, one.god);
                break;

            case 4:
                t = time(NULL);
                mytime = localtime(&t);
                if (mytime == NULL)
                {
                    printf("Не удалось определить текущую дату.\n");
                    break;
                }
                ty = mytime->tm_year + 1900;
                tm = mytime->tm_mon + 1;
                td = mytime->tm_mday;

                printf("\nВведите количество сотрудников (5..%d): ", MAXSOTR);
                if (scanf("%d", &n) != 1 || n < 5 || n > MAXSOTR)
                {
                    printf("Ошибка: количество записей должно быть от 5 до %d\n", MAXSOTR);
                    break;
                }

                for (i = 0; i < n; i++)
                {
                    printf("\nСотрудник %d:\n", i + 1);
                    printf("ФИО: ");
                    if (scanf("%29s %29s %29s", staff[i].fam, staff[i].imya, staff[i].otch) != 3)
                    {
                        printf("Ошибка ввода ФИО.\n");
                        break;
                    }
                    printf("Должность: ");
                    if (scanf(" %39[^\n]", staff[i].dolzh) != 1)
                    {
                        printf("Ошибка ввода должности.\n");
                        break;
                    }
                    printf("Зарплата: ");
                    if (scanf("%f", &staff[i].zarplata) != 1 || staff[i].zarplata < 0.0f)
                    {
                        printf("Ошибка ввода зарплаты.\n");
                        break;
                    }
                    printf("Дата рождения (день месяц год): ");
                    if (scanf("%d %d %d", &staff[i].den, &staff[i].mes, &staff[i].god) != 3 ||
                        checkdata(staff[i].den, staff[i].mes, staff[i].god, ty) == 0)
                    {
                        printf("Некорректная дата рождения.\n");
                        break;
                    }
                }
                if (i < n)
                {
                    break;
                }

                avg = sredzp(staff, n);
                printf("\nСредняя зарплата: %.2f\n", avg);
                printf("Сотрудники с зарплатой выше средней и возрастом менее 30 лет:\n");

                found = 0;
                for (i = 0; i < n; i++)
                {
                    age = vozrast(staff[i], ty, tm, td);
                    if (staff[i].zarplata > avg && age < 30)
                    {
                        printf("- %s %s %s | %s | ЗП: %.2f | Возраст: %d\n",
                               staff[i].fam, staff[i].imya, staff[i].otch,
                               staff[i].dolzh, staff[i].zarplata, age);
                        found = 1;
                    }
                }
                if (found == 0)
                {
                    printf("Подходящих сотрудников не найдено.\n");
                }
                break;

            case 0:
                printf("Завершение работы.\n");
                break;

            default:
                printf("Ошибка: неверный пункт меню.\n");
                break;
        }
    } while (choice != 0);
    return 0;
}

float dist(Point z, Point w)
{
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point seredina(Point z, Point w)
{
    Point m;

    m.name = 'M';
    m.x = (z.x + w.x) / 2.0f;
    m.y = (z.y + w.y) / 2.0f;
    return m;
}

int chetvert(Point z)
{
    if (z.x > 0 && z.y > 0)
    {
        return 1;
    }
    if (z.x < 0 && z.y > 0)
    {
        return 2;
    }
    if (z.x < 0 && z.y < 0)
    {
        return 3;
    }
    if (z.x > 0 && z.y < 0)
    {
        return 4;
    }
    return 0;
}

int centerline(char res[], const char text[])
{
    int symbols, i, left, right, pos;

    symbols = 0;
    for (i = 0; text[i] != '\0'; i++)
    {
        if (((unsigned char)text[i] & 0xC0) != 0x80)
        {
            symbols++;
        }
    }
    if (symbols > WINW)
    {
        return 0;
    }

    left = (WINW - symbols) / 2;
    right = WINW - symbols - left;
    pos = 0;

    for (i = 0; i < left; i++)
    {
        res[pos++] = '*';
    }
    for (i = 0; text[i] != '\0'; i++)
    {
        res[pos++] = text[i];
    }
    for (i = 0; i < right; i++)
    {
        res[pos++] = '*';
    }
    res[pos] = '\0';
    return 1;
}

int checkdata(int d, int m, int y, int tekyear)
{
    if (m < 1 || m > 12 || d < 1 || d > 31 || y < 1900 || y > tekyear)
    {
        return 0;
    }
    return 1;
}

float sredzp(Sotrudnik *arr, int n)
{
    int i;
    float sum;

    sum = 0.0f;
    for (i = 0; i < n; i++)
    {
        sum += arr[i].zarplata;
    }
    return sum / n;
}

int vozrast(Sotrudnik s, int ty, int tm, int td)
{
    int age;

    age = ty - s.god;
    if (tm < s.mes || (tm == s.mes && td < s.den))
    {
        age--;
    }
    return age;
}