#include <stdio.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Order {
    char id[20];
    char customer[50];
    struct Date date;
    float total;
    char status[20];
};

void inputOrder(struct Order *o);
void displayOrder(struct Order o);
void addOrder(struct Order list[], int *count);
void showAll(struct Order list[], int count);
void updateStatus(struct Order list[], int count);
void deleteOrder(struct Order list[], int *count);
void sortByTotal(struct Order list[], int count);
void searchOrder(struct Order list[], int count);

int main() {
    struct Order list[100];
    int count = 0, choice;

    do {
    	printf("\n======== Menu ========\n");
        printf("\n1. Nhap don hang\n");
        printf("2. Hien thi don hang\n");
        printf("3. Cap nhat trang thai\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep theo tong tien\n");
        printf("6. Tim kiem theo ma\n");
        printf("7. Thoat\n");
        printf("======================\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar();

        switch(choice){
            case 1: 
				addOrder(list, &count); 
				break;
            case 2: 
				showAll(list, count); 
				break;
            case 3: 
				updateStatus(list, count); 
				break;
            case 4: 
				deleteOrder(list, &count); 
				break;
            case 5: 
				sortByTotal(list, count); 
				break;
            case 6: 
				searchOrder(list, count); 
				break;
        }

    } while(choice != 7);

    return 0;
}

void inputOrder(struct Order *o) {
    printf("Ma don hang: ");
    fgets(o->id, 20, stdin); o->id[strcspn(o->id, "\n")] = 0;

    printf("Ten khach hang: ");
    fgets(o->customer, 50, stdin); o->customer[strcspn(o->customer, "\n")] = 0;

    printf("Ngay dat (d m y): ");
    scanf("%d %d %d", &o->date.day, &o->date.month, &o->date.year);
    getchar();

    printf("Tong tien: ");
    scanf("%f", &o->total);
    getchar();

    printf("Trang thai: ");
    fgets(o->status, 20, stdin); o->status[strcspn(o->status, "\n")] = 0;
}

void displayOrder(struct Order o) {
    printf("Ma: %s\n", o.id);
    printf("Khach hang: %s\n", o.customer);
    printf("Ngay dat: %02d/%02d/%04d\n", o.date.day, o.date.month, o.date.year);
    printf("Tong tien: %.2f\n", o.total);
    printf("Trang thai: %s\n", o.status);
}

void addOrder(struct Order list[], int *count) {
    int n;
    printf("So don hang muon them: ");
    scanf("%d", &n);
    getchar();

    for(int i = 0; i < n; i++){
        printf("\nDon hang %d:\n", *count + 1);
        inputOrder(&list[*count]);
        (*count)++;
    }
}

void showAll(struct Order list[], int count) {
    if(count == 0){ 
		printf("Danh sach rong!\n"); 
		return; }
    for(int i = 0; i < count; i++){
        printf("\nDon hang %d:\n", i+1);
        displayOrder(list[i]);
    }
}

void updateStatus(struct Order list[], int count) {
    char id[20];
    printf("Nhap ma don hang: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    for(int i = 0; i < count; i++){
        if(strcmp(list[i].id, id) == 0){
            printf("Trang thai moi: ");
            fgets(list[i].status, 20, stdin);
            list[i].status[strcspn(list[i].status, "\n")] = 0;
            printf("Da cap nhat!\n");
            return;
        }
    }
    printf("Khong tim thay!\n");
}

void deleteOrder(struct Order list[], int *count) {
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

void sortByTotal(struct Order list[], int count) {
    for(int i = 0; i < count - 1; i++)
        for(int j = i + 1; j < count; j++)
            if(list[i].total > list[j].total){
                struct Order t = list[i];
                list[i] = list[j];
                list[j] = t;
            }
    printf("Da sap xep!\n");
}

void searchOrder(struct Order list[], int count) {
    char id[20];
    printf("Nhap ma don hang: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    for(int i = 0; i < count; i++){
        if(strcmp(list[i].id, id) == 0){
            displayOrder(list[i]);
            return;
        }
    }
    printf("Khong tim thay!\n");
}
