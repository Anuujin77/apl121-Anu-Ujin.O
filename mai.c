/* APL121 · Бие даалт №2 — Агаарын чанарын мэдээллийн сан */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MAX 200
#define FILE_NAME "data/records.csv"

typedef struct {
    char district[40];  /* дүүрэг */
    char date[11];      /* ЖЖЖЖ-СС-ӨӨ */
    double pm25;
} Record;

const char *DISTRICTS[9] = {"Баянзүрх", "Баянгол", "Сүхбаатар", "Чингэлтэй",
    "Сонгинохайрхан", "Хан-Уул", "Налайх", "Багануур", "Багахангай"};

void readLine(char *s, int size);
double readNumber(const char *msg, double min, double max);
void readDate(char *date);
const char *category(double p);
void loadData(Record a[], int *n);
void saveData(const Record a[], int n);
void addRecord(Record a[], int *n);
void printRecord(const Record *r);
void printAll(const Record a[], int n);
void findByDistrict(const Record a[], int n);
void sortByPm(Record a[], int n);
double sumMonth(const Record a[], int n, const char *month, int *count);
void monthReport(const Record a[], int n);

int main(void) {
    Record records[MAX];
    int n = 0, choice;
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    loadData(records, &n);
    do {
        printf("\n1.Нэмэх 2.Жагсаалт 3.Хайх 4.Эрэмбэлэх 5.Сарын тайлан 0.Гарах\n");
        choice = (int)readNumber("Сонголт: ", 0, 5);
        switch (choice) {
            case 1: addRecord(records, &n); break;
            case 2: printAll(records, n); break;
            case 3: findByDistrict(records, n); break;
            case 4: sortByPm(records, n); printAll(records, n); break;
            case 5: monthReport(records, n); break;
            case 0: saveData(records, n); break;
        }
    } while (choice != 0);
    return 0;
}

/* Нэг мөр уншиж, төгсгөлийн Enter тэмдэгтийг хасна */
void readLine(char *s, int size) {
    int ch;
    if (fgets(s, size, stdin) == NULL) {
        printf("\nОролт дууслаа.\n");
        exit(0);
    }
    if (strchr(s, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    s[strcspn(s, "\r\n")] = '\0';
}

/* min..max хоорондох тоо оруулах хүртэл дахин асууна */
double readNumber(const char *msg, double min, double max) {
    char line[50], extra;
    double x;
    while (1) {
        printf("%s", msg);
        readLine(line, sizeof(line));
        if (sscanf(line, "%lf %c", &x, &extra) == 1 && x >= min && x <= max) {
            return x;
        }
        printf("Буруу утга! %g-%g хооронд оруулна уу.\n", min, max);
    }
}

/* Огноог тус тусад нь асууж ЖЖЖЖ-СС-ӨӨ болгоно */
void readDate(char *date) {
    int y = (int)readNumber("Он (2000-2100): ", 2000, 2100);
    int m = (int)readNumber("Сар (1-12): ", 1, 12);
    int d = (int)readNumber("Өдөр (1-31): ", 1, 31);
    sprintf(date, "%04d-%02d-%02d", y, m, d);
}

const char *category(double p) {
    if (p <= 9) return "Сайн";
    if (p <= 35.4) return "Дунд зэрэг";
    if (p <= 55.4) return "Эмзэг бүлэгт хортой";
    if (p <= 125.4) return "Хортой";
    if (p <= 225.4) return "Маш хортой";
    return "Аюултай";
}

/* Файлаас уншина. Файл байхгүй бол хоосон эхэлнэ */
void loadData(Record a[], int *n) {
    FILE *f = fopen(FILE_NAME, "r");
    if (f == NULL) return;
    while (*n < MAX && fscanf(f, " %39[^,],%10[^,],%lf",
           a[*n].district, a[*n].date, &a[*n].pm25) == 3) {
        (*n)++;
    }
    fclose(f);
}

void saveData(const Record a[], int n) {
    int i;
    FILE *f = fopen(FILE_NAME, "w");
    if (f == NULL) {
        printf("Хадгалж чадсангүй! data хавтас байгаа эсэхийг шалгана уу.\n");
        return;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%g\n", a[i].district, a[i].date, a[i].pm25);
    }
    fclose(f);
    printf("%d бичлэг хадгаллаа.\n", n);
}

/* n-ийг заагчаар авч нэгээр нэмэгдүүлнэ */
void addRecord(Record a[], int *n) {
    int i, k;
    if (*n >= MAX) {
        printf("Сан дүүрсэн.\n");
        return;
    }
    for (i = 0; i < 9; i++) printf("%d.%s ", i + 1, DISTRICTS[i]);
    printf("\n");
    k = (int)readNumber("Дүүргийн дугаар: ", 1, 9);
    strcpy(a[*n].district, DISTRICTS[k - 1]);
    readDate(a[*n].date);
    a[*n].pm25 = readNumber("PM2.5 (0-1000): ", 0, 1000);
    (*n)++;
    printf("Нэмэгдлээ.\n");
}

void printRecord(const Record *r) {
    printf("%s | %s | %g | %s\n", r->date, r->district, r->pm25, category(r->pm25));
}

void printAll(const Record a[], int n) {
    int i;
    if (n == 0) printf("Бичлэг алга.\n");
    for (i = 0; i < n; i++) printRecord(&a[i]);
}

void findByDistrict(const Record a[], int n) {
    int i, k, found = 0;
    for (i = 0; i < 9; i++) printf("%d.%s ", i + 1, DISTRICTS[i]);
    printf("\n");
    k = (int)readNumber("Хайх дүүргийн дугаар: ", 1, 9);
    for (i = 0; i < n; i++) {
        if (strcmp(a[i].district, DISTRICTS[k - 1]) == 0) {
            printRecord(&a[i]);
            found = 1;
        }
    }
    if (!found) printf("Олдсонгүй.\n");
}

/* Bubble sort: PM2.5 ихээс бага */
void sortByPm(Record a[], int n) {
    int i, j;
    Record tmp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (a[j].pm25 < a[j + 1].pm25) {
                tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }
}

/* Рекурс: эхний n бичлэгээс тухайн сарынхыг нэмнэ */
double sumMonth(const Record a[], int n, const char *month, int *count) {
    double sum;
    if (n == 0) return 0;                       /* зогсох нөхцөл */
    sum = sumMonth(a, n - 1, month, count);     /* өөрийгөө дуудна */
    if (strncmp(a[n - 1].date, month, 7) == 0) {
        sum += a[n - 1].pm25;
        (*count)++;
    }
    return sum;
}

void monthReport(const Record a[], int n) {
    char month[8];
    int count = 0;
    double sum;
    int y = (int)readNumber("Он (2000-2100): ", 2000, 2100);
    int m = (int)readNumber("Сар (1-12): ", 1, 12);
    sprintf(month, "%04d-%02d", y, m);
    sum = sumMonth(a, n, month, &count);
    if (count == 0) {
        printf("Энэ сард бичлэг алга.\n");
        return;
    }
    printf("%s: %d хэмжилт, дундаж %.1f (%s)\n",
           month, count, sum / count, category(sum / count));
}
