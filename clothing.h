#ifndef CLOTHING_H
#define CLOTHING_H

typedef struct Clothing {
    int id;
    char name[100];
    char brand[100];
    char siz[10];
    float price;
    int quant;

    struct Clothing *next;
    struct Clothing *prev;
} clothing;

typedef struct {
    clothing *fr;
    clothing *lt;
    int n;
} clothing_list;

void load_CL (clothing_list *list, const char *filename);
void save_CL (clothing_list *list, const char *filename);
void free_CL (clothing_list *list);
void add_CL (clothing_list *list, int id, const char *name, const char *brand, const char *siz, float price, int quant);
void print_CL (clothing_list *list);
void del_CL (clothing_list *list, int index);
void edit_CL (clothing_list *list);
void search_CL (clothing_list *list);

#endif // CLOTHING_H
