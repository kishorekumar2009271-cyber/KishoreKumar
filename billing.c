/* billing.c - Module 3: Billing and payment */
#include "restaurant.h"

float calculateBill(FoodItem *m, Order *o, float *subOut, float *discOut, float *gstOut) {
    auto float sub = 0, disc = 0, gst, total, pct = 0, line;   /* auto: temporary bill values */
    auto int i, id;

    printf("\n============ %s ============\n", restaurantName);
    printf("Bill No: %d    Customer: %s\n", o->orderNo, o->custName);
    printf("------------------------------------------------\n");
    for (i = 0; i < o->count; i++) {
        id = o->itemId[i];
        line = m[id-1].price * o->qty[i];
        sub += line;
        printf("%-22s %2d x %7.2f = %8.2f\n", m[id-1].name, o->qty[i], m[id-1].price, line);
    }
    /* Unique feature: automatic discount tiers */
    if (sub >= 1000) pct = 15;
    else if (sub > 500) pct = 10;
    disc = sub * pct / 100;
    gst = (sub - disc) * gstRate / 100;
    total = sub - disc + gst;

    printf("------------------------------------------------\n");
    printf("Subtotal            : %9.2f\n", sub);
    printf("Discount (%2.0f%%)      : %9.2f\n", pct, disc);
    printf("GST (%.1f%%)          : %9.2f\n", gstRate, gst);
    printf("TOTAL               : %9.2f\n", total);
    printf("================================================\n");

    *subOut = sub; *discOut = disc; *gstOut = gst;
    return total;
}

/* Unique feature: split the bill among table members */
void splitBill(float total) {
    int p = 1;
    printf("Split bill among how many people (1 = no split): ");
    if (scanf("%d", &p) != 1 || p < 1) p = 1;
    if (p > 1) printf("Each person pays: Rs %.2f\n", total / p);
}

void recordPayment(Order *o, float sub, float disc, float gst, float total) {
    PaymentInfo p;
    int ch = 1;
    const char *mode, *ref;
    FILE *fp;

    printf("Payment mode  1.Cash  2.Card  3.UPI : ");
    if (scanf("%d", &ch) != 1) ch = 1;
    if (ch == 2) { printf("Card last 4 digits: "); scanf("%4s", p.cardLast4); mode = "CARD"; ref = p.cardLast4; }
    else if (ch == 3) { printf("UPI transaction ref: "); scanf("%24s", p.upiRef); mode = "UPI"; ref = p.upiRef; }
    else { strcpy(p.cash, "CASH"); mode = "CASH"; ref = p.cash; }
    printf("Payment received by %s (%s). Thank you!\n", mode, ref);

    fp = fopen(BILL_FILE, "a");
    if (!fp) { printf("Cannot write bill record\n"); return; }
    fprintf(fp, "%d|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n", o->orderNo, o->custName, mode, sub, disc, gst, total, ref);
    fclose(fp);
}
