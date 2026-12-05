#include <stdio.h>
#include "clothing.h"

int main()
{
    clothing_list list;
    list.lt = NULL;
    list.fr = NULL;
    list.n = 0;
    int choice = -1;

    load_CL(&list, "clothes.txt");
    while (choice != 0) {
        printf("\n1. Display all products\n");
        printf("2. Add product\n");
        printf("3. Delete product\n");
        printf("4. Edit product\n");
        printf("5. Found product\n");
        printf("6. Save\n");
        printf("0. Exit\n");
        printf("\nYour choice: ");
        scanf("%i", &choice);
        printf("\n");

        if (choice == 1) {
            print_CL(&list);
        } else if (choice == 2) {
            int id, quant;
            float price;
            char name[100], brand[100], siz[10];

            printf("Enter id : "); scanf("%i", &id);
            printf("Enter name : "); scanf("%s", name);
            printf("Enter brand : "); scanf("%s", brand);
            printf("Enter size : "); scanf("%s", siz);
            printf("Enter price : "); scanf("%f", &price);
            printf("Enter quantity : "); scanf("%i", &quant);

            add_CL(&list, id, name, brand, siz, price, quant);
        } else if (choice == 3) {
            int index;
            printf("Which number to delete? "); scanf("%i", &index);
            del_CL(&list, index - 1);
        } else if (choice == 4) {
            edit_CL(&list);
        } else if (choice == 5) {
            search_CL(&list);
        } else if (choice == 6) {
            save_CL(&list, "clothes.txt");
            printf("Save successfully.\n");
        }
    }
    free_CL(&list);
    return 0;
}
