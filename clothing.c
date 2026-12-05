#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "clothing.h"

// загр из файла
void load_CL(clothing_list *list, const char *filename) {

    FILE *f = fopen(filename, "r");
    if (!f) return;

    int id, quant;
    float price;
    char name[100], brand[100], siz[10];

    while (fscanf(f, "%i %s %s %s %f %i", &id, name, brand, siz, &price, &quant) == 6) {
        add_CL(list, id, name, brand, siz, price, quant);
    }
    fclose(f);
}

// сохр в файл
void save_CL(clothing_list *list, const char *filename) {

    FILE *f = fopen(filename, "w");
    if (!f) return;

    clothing *curr = list->fr;
    while (curr != NULL) {
        fprintf(f, "%i %s %s %s %2.f %i\n", curr->id, curr->name, curr->brand, curr->siz, curr->price, curr->quant);
        curr = curr->next;
    }
    fclose(f);
}

// чистка
void free_CL(clothing_list *list) {

    clothing *curr = list->fr;
    while (curr != NULL) {
        clothing *temp = curr;
        curr = curr->next;
        free(temp);
    }
    list->fr = NULL;
    list->lt = NULL;
    list->n = 0;
}

// добавить элемент
void add_CL(clothing_list *list, int id, const char *name, const char *brand, const char *siz, float price, int quant) {

    clothing *new_item = (clothing*)malloc(sizeof(clothing));
    new_item->id = id;
    strcpy(new_item->name, name);
    strcpy(new_item->brand, brand);
    strcpy(new_item->siz, siz);
    new_item->price = price;
    new_item->quant = quant;
    new_item->next = NULL;

    if (list->fr == NULL) {
        new_item->prev = NULL;
        list->fr = new_item;
        list->lt = new_item;
    } else {
        new_item->prev = list->lt;
        list->lt->next = new_item;
        list->lt = new_item;
    }
    list->n++;
}

// вывод
void print_CL(clothing_list *list) {

    if (list->fr == NULL) {
        printf("No data.\n");
        return;
    }
    clothing *curr = list->fr;
    printf("\nList of products \n");

    while (curr != NULL) {
        printf("ID: %-3i | %-15s | Brand: %-15s | Size: %-5s | %-10.2f rub. | Quantity: %-5i\n", curr->id, curr->name, curr->brand, curr->siz, curr->price, curr->quant);
        curr = curr->next;
    }
    printf("\n");
}

// удаление
void del_CL(clothing_list *list, int index) {

    if (index < 0 || index >= list->n) {
        printf("Incorrect index.\n");
        return;
    }

    clothing *curr = list->fr;
    for (int i = 0; i < index; i++) {
        curr = curr->next;
    }

    if (curr->prev) curr->prev->next = curr->next;
    else list->fr = curr->next;

    if (curr->next) curr->next->prev = curr->prev;
    else list->lt = curr->prev;

    free(curr);
    list->n--;
    printf("Delete successfully.\n");
}

// редакт
void edit_CL(clothing_list *list) {

    if (list->fr == NULL) {
        printf("No data.\n");
        return;
    }

    int index;
    printf("Enter the number to edit: ");
    while (getchar() != '\n'); // чистка буфера
    scanf("&i", &index);
    index--;

    clothing *curr = list->fr;
    for (int i = 0; i < index; i++) curr = curr->next;

    int choice = -1;
    while (choice != 0) {
        printf("\n Edit product \n");
        printf("1. Name (current: %s)\n", curr->name);
        printf("2. Brand (current: %s)\n", curr->brand);
        printf("3. Size (current: %s)\n", curr->siz);
        printf("4. Price (current: %f)\n", curr->price);
        printf("5. Quantity (current: %i)\n", curr->quant);
        printf("0. Finish editing\n");
        printf("What do you want to change: ");
        while (getchar() != '\n');
        scanf("%i", &choice);

        if (choice == 1) {
            printf("Enter new name: ");
            scanf("%s", curr->name);
        } else if (choice == 2) {
            printf("Enter new brand: ");
            scanf("%s", curr->brand);
        } else if (choice == 3) {
            printf("Enter new size: ");
            scanf("%s", curr->siz);
        } else if (choice == 4) {
            printf("Enter new price: ");
            scanf("%f", &curr->price);
        } else if (choice == 5) {
            printf("Enter new quantity: ");
            scanf("%i", &curr->quant);
        } else if (choice == 0) {
            printf("Editing is complete.\n");
        }
    }
}

// поиск по размеру или бренду
void search_CL(clothing_list *list) {

    int choice;
    printf("Search\n 1. By brand\n 2. By size\n Your choice: ");
    scanf("%i", &choice);

    clothing *curr = list->fr;
    int found = 0;

    if (choice == 1) {
        char brand[100];
        printf("Enter brand: ");
        scanf("%s", brand);

        while (curr != NULL) {
            if (strcmp(curr->brand, brand) == 0) {
                printf("Found: ID: %-3i | %-15s | %-15s | %-5s | %-10.2f rub| %-5i\n", curr->id, curr->name, curr->brand, curr->siz, curr->price, curr->quant);
                found = 1;
            }
            curr = curr->next;
        }
    } else if (choice == 2) {
        char siz[10];
        printf("Enter size: "); scanf("%s", siz);

        while (curr != NULL) {
            if (strcmp(curr->siz, siz) == 0) {
                printf("Found: ID: %-3i | %-15s | %-15s | %-5s | %-10.2f rub| %-5i\n", curr->id, curr->name, curr->brand, curr->siz, curr->price, curr->quant);
                found = 1;
            }
            curr = curr->next;
        }
    }

    if (!found) printf("No matches found.\n");
}








