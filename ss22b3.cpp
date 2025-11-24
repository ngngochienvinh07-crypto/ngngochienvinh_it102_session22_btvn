#include <stdio.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Student {
    char id[20];
    char name[50];
    struct Date dob;
    char address[100];
    char phone[20];
};

void inputStudent(struct Student *s);
void displayStudent(struct Student s);
void addStudent(struct Student list[], int *count);
void showAll(struct Student list[], int count);
void appendStudent(struct Student list[], int *count);
void deleteStudent(struct Student list[], int *count);
void updateStudent(struct Student list[], int count);
void sortByName(struct Student list[], int count);
void searchStudent(struct Student list[], int count);

int main() {
    struct Student list[100];
    int count = 0, choice;

    do {
    	printf("\n======== Menu ========\n");
        printf("1. Nhap danh sach\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Them sinh vien\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin theo ma\n");
        printf("6. Sap xep theo ten\n");
        printf("7. Tim kiem theo ma\n");
        printf("8. Thoat\n");
        printf("======================\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar();

        switch(choice){
            case 1: 
				addStudent(list, &count); 
				break;
            case 2: 
				showAll(list, count); 
				break;
            case 3: 
				appendStudent(list, &count); 
				break;
            case 4: 
				deleteStudent(list, &count); 
				break;
            case 5: 
				updateStudent(list, count); 
				break;
            case 6: 
				sortByName(list, count); 
				break;
            case 7: 
				searchStudent(list, count); 
				break;
        }
    } while(choice != 8);

    return 0;
}

void inputStudent(struct Student *s) {
    printf("Ma SV: ");
    fgets(s->id, 20, stdin); s->id[strcspn(s->id, "\n")] = 0;

    printf("Ho ten: ");
    fgets(s->name, 50, stdin); s->name[strcspn(s->name, "\n")] = 0;

    printf("Ngay sinh (d m y): ");
    scanf("%d %d %d", &s->dob.day, &s->dob.month, &s->dob.year);
    getchar();

    printf("Dia chi: ");
    fgets(s->address, 100, stdin); s->address[strcspn(s->address, "\n")] = 0;

    printf("Dien thoai: ");
    fgets(s->phone, 20, stdin); s->phone[strcspn(s->phone, "\n")] = 0;
}

void displayStudent(struct Student s) {
    printf("Ma: %s\n", s.id);
    printf("Ho ten: %s\n", s.name);
    printf("Ngay sinh: %02d/%02d/%04d\n", s.dob.day, s.dob.month, s.dob.year);
    printf("Dia chi: %s\n", s.address);
    printf("Dien thoai: %s\n", s.phone);
}

void addStudent(struct Student list[], int *count) {
    int n;
    printf("Nhap so luong: ");
    scanf("%d", &n);
    getchar();

    for(int i = 0; i < n; i++){
        printf("\nSinh vien %d:\n", *count + 1);
        inputStudent(&list[*count]);
        (*count)++;
    }
}

void showAll(struct Student list[], int count) {
    if(count == 0){ 
		printf("Danh sach rong!\n"); 
		return; }
    for(int i = 0; i < count; i++){
        printf("\nSinh vien %d:\n", i+1);
        displayStudent(list[i]);
    }
}

void appendStudent(struct Student list[], int *count) {
    printf("\nThem sinh vien:\n");
    inputStudent(&list[*count]);
    (*count)++;
}

void deleteStudent(struct Student list[], int *count) {
    char id[20];
    printf("Nhap ma can xoa: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    for(int i = 0; i < *count; i++){
        if(strcmp(list[i].id, id) == 0){
            for(int j = i; j < *count - 1; j++)
                list[j] = list[j+1];
            (*count)--;
            printf("Da xoa!\n");
            return;
        }
    }
    printf("Khong tim thay!\n");
}

void updateStudent(struct Student list[], int count) {
    char id[20];
    printf("Nhap ma can cap nhat: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    for(int i = 0; i < count; i++){
        if(strcmp(list[i].id, id) == 0){
            printf("Nhap thong tin moi:\n");
            inputStudent(&list[i]);
            printf("Da cap nhat!\n");
            return;
        }
    }
    printf("Khong tim thay!\n");
}

void sortByName(struct Student list[], int count) {
    for(int i = 0; i < count - 1; i++)
        for(int j = i + 1; j < count; j++)
            if(strcmp(list[i].name, list[j].name) > 0){
                struct Student tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
    printf("Da sap xep!\n");
}

void searchStudent(struct Student list[], int count) {
    char id[20];
    printf("Nhap ma can tim: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    for(int i = 0; i < count; i++){
        if(strcmp(list[i].id, id) == 0){
            printf("\nThong tin sinh vien:\n");
            displayStudent(list[i]);
            return;
        }
    }
    printf("Khong tim thay!\n");
}
