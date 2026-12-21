/* report.c - Module 4: Reports and settings */
#include "restaurant.h"

void generateSalesReport(void) {
    FILE *fp = fopen(BILL_FILE, "r");
    char line[200], name[30], mode[8];
    int no, cnt = 0;
    float s, d, g, t, sumS = 0, sumD = 0, sumG = 0, sumT = 0, modeTot[3] = {0, 0, 0};

    printf("\n========== DAILY SALES REPORT ==========\n");
    if (!fp) { printf("No sales yet\n"); return; }
    while (fgets(line, sizeof line, fp)) {
        if (sscanf(line, "%d|%29[^|]|%7[^|]|%f|%f|%f|%f", &no, name, mode, &s, &d, &g, &t) != 7) continue;
        printf("Order #%-3d %-10s %-5s Rs %9.2f\n", no, name, mode, t);
        sumS += s; sumD += d; sumG += g; sumT += t; cnt++;
        if (strcmp(mode, "CASH") == 0) modeTot[0] += t;
        else if (strcmp(mode, "CARD") == 0) modeTot[1] += t;
        else modeTot[2] += t;
    }
    fclose(fp);
    printf("----------------------------------------\n");
    printf("Total orders   : %d\n", cnt);
    printf("Gross sales    : Rs %.2f\n", sumS);
    printf("Discounts given: Rs %.2f\n", sumD);
    printf("GST collected  : Rs %.2f\n", sumG);
    printf("NET SALES      : Rs %.2f\n", sumT);
    printf("By mode -> Cash: %.2f | Card: %.2f | UPI: %.2f\n", modeTot[0], modeTot[1], modeTot[2]);
}

void showTopSellers(FoodItem *m, int n) {
    FILE *fp = fopen(ORDER_FILE, "rb");
    Order o;
    int sold[MAXMENU + 1] = {0};
    int i, k, best, rank;

    printf("\n========== TOP SELLERS ==========\n");
    if (!fp) { printf("No orders yet\n"); return; }
    while (fread(&o, sizeof(Order), 1, fp) == 1)
        for (k = 0; k < o.count; k++) sold[o.itemId[k]] += o.qty[k];
    fclose(fp);

    for (rank = 1; rank <= 5; rank++) {
        best = 0;
        for (i = 1; i <= n; i++) if (sold[i] > sold[best]) best = i;
        if (best == 0 || sold[best] == 0) break;
        printf("%d. %-24s %d sold\n", rank, m[best-1].name, sold[best]);
        sold[best] = 0;
    }
}

void showLowStock(FoodItem *m, int n) {
    int i, found = 0;
    printf("\n--- LOW STOCK ALERT (below 5) ---\n");
    for (i = 0; i < n; i++)
        if (m[i].stock < 5) { printf("%-24s only %d left\n", m[i].name, m[i].stock); found = 1; }
    if (!found) printf("All items sufficiently stocked\n");
}

void changeSettings(void) {
    float g;
    printf("\nRestaurant: %s\nCurrent GST: %.1f%%\n", restaurantName, gstRate);
    printf("New GST %% (0 = keep current): ");
    if (scanf("%f", &g) == 1 && g > 0 && g < 100) { gstRate = g; printf("GST set to %.1f%%\n", gstRate); }
}
