#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Агаарын чанарын хэмжилтийн бүтэц
typedef struct {
    char date[20];
    char district[50];
    float pm25;
} Measurement;

// Функцүүдийн зарлал
void showMenu();
void addMeasurement(Measurement data[], int *count);
void displayMeasurements(Measurement data[], int count);
void searchDistrict(Measurement data[], int count);
void sortMeasurements(Measurement data[], int count);
float findMaximum(Measurement data[], int count);

int main() {

    Measurement data[MAX];
    int count = 0;
    int choice;

    do {
        showMenu();

        printf("Songoltoo oruulna uu: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addMeasurement(data, &count);
                break;

            case 2:
                displayMeasurements(data, count);
                break;

            case 3:
                searchDistrict(data, count);
                break;

            case 4:
                sortMeasurements(data, count);
                break;

            case 5:
                printf("Hamgiin ih PM2.5: %.2f\n",
                       findMaximum(data, count));
                break;

            case 0:
                printf("Program duuslaa.\n");
                break;

            default:
                printf("Buruu songolt! Dahin oroldono uu.\n");
        }

    } while (choice != 0);

    return 0;
}

// Үндсэн цэс
void showMenu() {
    printf("\n===== AIR QUALITY SYSTEM =====\n");
    printf("1. Hemjilt nemekh\n");
    printf("2. Buh hemjilt harah\n");
    printf("3. Duurgeer haih\n");
    printf("4. PM2.5-aar erembeleh\n");
    printf("5. Hamgiin ih bohirdol oloh\n");
    printf("0. Garah\n");
}
