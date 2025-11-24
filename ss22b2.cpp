#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void addContact(struct Contact contacts[], int *count);
void displayContacts(struct Contact contacts[], int count);
void searchByName(struct Contact contacts[], int count);
void deleteByName(struct Contact contacts[], int *count);

int main() {
    struct Contact contacts[100];
    int count = 0, choice;

    do {
    	printf("\n======== Menu ========\n");
        printf("1. Them lien he\n");
        printf("2. Hien thi tat ca\n");
        printf("3. Tim kiem theo ten\n");
        printf("4. Xoa lien he theo ten\n");
        printf("5. Thoat\n");
        printf("======================\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: 
				addContact(contacts, &count); 
				break;
            case 2: 
				displayContacts(contacts, count); 
				break;
            case 3: 
				searchByName(contacts, count); 
				break;
            case 4: 
				deleteByName(contacts, &count); 
				break;
        }

    } while (choice != 5);

    return 0;
}

void addContact(struct Contact contacts[], int *count) {
    printf("Ten: ");
    fgets(contacts[*count].name, 50, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = '\0';

    printf("So dien thoai: ");
    fgets(contacts[*count].phoneNumber, 15, stdin);
    contacts[*count].phoneNumber[strcspn(contacts[*count].phoneNumber, "\n")] = '\0';

    printf("Email: ");
    fgets(contacts[*count].email, 50, stdin);
    contacts[*count].email[strcspn(contacts[*count].email, "\n")] = '\0';

    (*count)++;
}

void displayContacts(struct Contact contacts[], int count) {
    if (count == 0) {
        printf("Chua co lien he!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nLien he %d\n", i + 1);
        printf("Ten: %s\n", contacts[i].name);
        printf("So dien thoai: %s\n", contacts[i].phoneNumber);
        printf("Email: %s\n", contacts[i].email);
    }
}

void searchByName(struct Contact contacts[], int count) {
    char name[50];
    printf("Nhap ten can tim: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("\nTim thay:\n");
            printf("Ten: %s\n", contacts[i].name);
            printf("So dien thoai: %s\n", contacts[i].phoneNumber);
            printf("Email: %s\n", contacts[i].email);
            return;
        }
    }
    printf("Khong tim thay!\n");
}

void deleteByName(struct Contact contacts[], int *count) {
    char name[50];
    printf("Nhap ten can xoa: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            for (int j = i; j < *count - 1; j++)
                contacts[j] = contacts[j + 1];
            (*count)--;
            printf("Da xoa lien he!\n");
            return;
        }
    }
    printf("Khong tim thay de xoa!\n");
}
