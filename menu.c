/* menu.c - Module 1: Menu management */
#include "restaurant.h"

static const struct { const char *name; float price; int stock; char type; } defaults[] = {
    /* Veg breakfast */
    {"Idli (2 pcs)",30,30,'V'},{"Medu Vada",35,30,'V'},{"Plain Dosa",50,30,'V'},{"Masala Dosa",70,30,'V'},
    {"Ghee Roast",85,25,'V'},{"Pongal",55,25,'V'},{"Poori Masala",60,25,'V'},{"Uttapam",65,25,'V'},
    /* Veg main course */
    {"Veg Meals",120,40,'V'},{"Paneer Butter Masala",160,20,'V'},{"Kadai Paneer",170,20,'V'},{"Dal Tadka",110,20,'V'},
    {"Veg Biryani",130,25,'V'},{"Veg Fried Rice",110,25,'V'},{"Veg Noodles",100,25,'V'},{"Chapati (2 pcs)",40,40,'V'},
    {"Butter Naan",35,40,'V'},{"Mushroom Masala",150,15,'V'},
    /* Veg starters */
    {"Gobi 65",90,20,'V'},{"Paneer Tikka",150,15,'V'},{"Veg Manchurian",110,20,'V'},
    /* Non-veg */
    {"Chicken Biryani",180,30,'N'},{"Mutton Biryani",260,20,'N'},{"Egg Biryani",140,20,'N'},{"Chicken 65",150,25,'N'},
    {"Chilli Chicken",170,20,'N'},{"Butter Chicken",220,15,'N'},{"Chicken Fried Rice",140,20,'N'},{"Chicken Noodles",130,20,'N'},
    {"Egg Dosa",80,20,'N'},{"Omelette",40,30,'N'},{"Fish Fry",200,15,'N'},{"Prawn Fry",240,4,'N'},
    {"Mutton Chukka",250,3,'N'},{"Tandoori Chicken",260,12,'N'},{"Parotta (2 pcs)",40,50,'N'},{"Chicken Kothu Parotta",130,20,'N'},
    /* Drinks */
    {"Tea",15,60,'V'},{"Filter Coffee",20,60,'V'},{"Lime Soda",30,40,'V'},{"Fresh Juice",50,30,'V'},
    {"Buttermilk",20,40,'V'},{"Cold Coffee",60,30,'V'},
    /* Desserts */
    {"Gulab Jamun",40,30,'V'},{"Ice Cream",50,30,'V'},{"Payasam",45,20,'V'},{"Rasamalai",60,20,'V'}
};

int initMenu(FoodItem *m) {
    int i, n = sizeof(defaults) / sizeof(defaults[0]);
    for (i = 0; i < n; i++) {
        m[i].id = i + 1;
        strcpy(m[i].name, defaults[i].name);
        m[i].price = defaults[i].price;
        m[i].stock = defaults[i].stock;
        m[i].type = defaults[i].type;
    }
    return n;
}

int loadMenu(FoodItem *m) {
    FILE *fp = fopen(MENU_FILE, "rb");
    int n;
    if (!fp) { n = initMenu(m); saveMenu(m, n); return n; }
    n = (int)fread(m, sizeof(FoodItem), MAXMENU, fp);
    fclose(fp);
    return n;
}

void saveMenu(FoodItem *m, int n) {
    FILE *fp = fopen(MENU_FILE, "wb");
    if (!fp) { printf("Cannot save menu file\n"); return; }
    fwrite(m, sizeof(FoodItem), n, fp);
    fclose(fp);
}

void displayMenu(FoodItem *m, int n, char filter) {
    register int i;
    int shown = 0;
    printf("\n------ %s : MENU ------\n", restaurantName);
    printf("ID  T  %-26s %7s  Stock\n", "Item", "Price");
    for (i = 0; i < n; i++) {
        if (filter != 'A' && m[i].type != filter) continue;
        printf("%-3d %c  %-26s %7.2f  ", m[i].id, m[i].type, m[i].name, m[i].price);
        if (m[i].stock == 0) printf("SOLD OUT\n");
        else if (m[i].stock < 5) printf("%d [LOW]\n", m[i].stock);
        else printf("%d\n", m[i].stock);
        shown++;
    }
    printf("(V = Veg, N = Non-Veg) | %d items\n", shown);
}

void addFoodItem(FoodItem *m, int *n) {
    FoodItem *p;
    if (*n >= MAXMENU) { printf("Menu is full\n"); return; }
    p = &m[*n];
    p->id = *n + 1;
    printf("Item name: ");  scanf(" %29[^\n]", p->name);
    printf("Price: ");      scanf("%f", &p->price);
    printf("Stock: ");      scanf("%d", &p->stock);
    printf("Type (V/N): "); scanf(" %c", &p->type);
    if (p->type != 'N') p->type = 'V';
    (*n)++;
    saveMenu(m, *n);
    printf("Added '%s' with ID %d\n", p->name, p->id);
}

void updateStock(FoodItem *m, int n) {
    int id, s;
    printf("Item ID: "); scanf("%d", &id);
    if (id < 1 || id > n) { printf("Invalid ID\n"); return; }
    printf("%s - current stock %d. New stock: ", m[id-1].name, m[id-1].stock);
    scanf("%d", &s);
    if (s < 0) { printf("Invalid stock\n"); return; }
    m[id-1].stock = s;
    saveMenu(m, n);
    printf("Stock updated\n");
}
