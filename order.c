/* order.c - Module 2: Order handling */
#include "restaurant.h"

static int orderCount = 0;      /* static: running order number */
static int counterLoaded = 0;

static void loadCounter(void) {
    FILE *fp = fopen(ORDER_FILE, "rb");
    if (fp) {
        fseek(fp, 0, SEEK_END);
        orderCount = (int)(ftell(fp) / sizeof(Order));
        fclose(fp);
    }
    counterLoaded = 1;
}

int nextOrderNo(void) {
    if (!counterLoaded) loadCounter();
    return ++orderCount;
}

int placeOrder(FoodItem *m, int n, Order *o, int id, int q) {
    int k;
    if (id < 1 || id > n || q < 1) { printf("Invalid item or quantity\n"); return 0; }
    if (m[id-1].stock < q) { printf("Only %d left for %s\n", m[id-1].stock, m[id-1].name); return 0; }
    for (k = 0; k < o->count; k++)
        if (o->itemId[k] == id) { o->qty[k] += q; break; }
    if (k == o->count) {
        if (o->count >= MAXI) { printf("Order is full\n"); return 0; }
        o->itemId[k] = id; o->qty[k] = q; o->count++;
    }
    m[id-1].stock -= q;
    printf("Added %d x %s\n", q, m[id-1].name);
    return 1;
}

int cancelItem(FoodItem *m, int n, Order *o, int id) {
    int k, j;
    (void)n;
    for (k = 0; k < o->count; k++) {
        if (o->itemId[k] == id) {
            m[id-1].stock += o->qty[k];
            for (j = k; j < o->count - 1; j++) { o->itemId[j] = o->itemId[j+1]; o->qty[j] = o->qty[j+1]; }
            o->count--;
            printf("Removed %s from order\n", m[id-1].name);
            return 1;
        }
    }
    printf("That item is not in this order\n");
    return 0;
}

void takeOrder(FoodItem *m, int n, Order *o, Customer *c) {
    int id = 0, q = 0;
    o->count = 0;
    printf("Customer name: "); scanf("%29s", c->name);
    printf("Phone: ");         scanf("%14s", c->phone);
    while (1) {
        printf("Item ID (0 = done, -1 = remove item): ");
        if (scanf("%d", &id) != 1 || id == 0) break;
        if (id == -1) {
            printf("Remove which item ID: ");
            if (scanf("%d", &id) == 1) cancelItem(m, n, o, id);
            continue;
        }
        printf("Quantity: ");
        if (scanf("%d", &q) != 1) break;
        placeOrder(m, n, o, id, q);
    }
}

void saveOrder(Order *o) {
    FILE *fp = fopen(ORDER_FILE, "ab");
    if (!fp) { printf("Cannot save order\n"); return; }
    fwrite(o, sizeof(Order), 1, fp);
    fclose(fp);
}
