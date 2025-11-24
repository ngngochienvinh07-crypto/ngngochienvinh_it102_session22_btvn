#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

void addStudents(struct Student students[], int *count);
void displayStudents(struct Student students[], int count);
void calcAverageGrade(struct Student students[], int count);

int main() {
    struct Student students[100];
    int count = 0, choice;

    do {
    	printf("\n======== Menu ========\n");
        printf("1. Nhap thong tin\n");
        printf("2. Hien thi\n");
        printf("3. Tinh diem trung binh\n");
        printf("4. Thoat\n");
        printf("======================\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: 
				addStudents(students, &count); 
				break;
            case 2: 
				displayStudents(students, count); 
				break;
            case 3: 
				calcAverageGrade(students, count); 
				break;
        }

    } while (choice != 4);

    return 0;
}

void addStudents(struct Student students[], int *count) {
    int n;
    printf("Nhap so luong: ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        printf("\nHoc sinh %d\n", *count + 1);

        printf("Ten: ");
        fgets(students[*count].name, 50, stdin);
        students[*count].name[strcspn(students[*count].name, "\n")] = '\0';

        printf("Tuoi: ");
        scanf("%d", &students[*count].age);

        printf("Diem: ");
        scanf("%f", &students[*count].grade);
        getchar();

        (*count)++;
    }
}

void displayStudents(struct Student students[], int count) {
    if (count == 0) {
        printf("Chua co du lieu!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nHoc sinh %d\n", i + 1);
        printf("Ten: %s\n", students[i].name);
        printf("Tuoi: %d\n", students[i].age);
        printf("Diem: %.2f\n", students[i].grade);
    }
}

void calcAverageGrade(struct Student students[], int count) {
    if (count == 0) {
        printf("Chua co du lieu!\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < count; i++)
        sum += students[i].grade;

    printf("Diem trung binh: %.2f\n", sum / count);
}
