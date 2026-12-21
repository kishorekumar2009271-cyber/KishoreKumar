/* main.c - main menu + shared settings (extern variables are defined here) */
#include "restaurant.h"

float gstRate = 5.0f;
char restaurantName[40] = "Annapoorna Veg & Non-Veg Hotel";

int main(void) {
    FoodItem menu[MAXMENU];
    int n = loadMenu(menu);
    int ch = 0, f;

    do {
        printf("\n===== %s =====\n", restaurantName);
        printf("1. Show Menu\n2. New Order and Bill\n3. Add Food Item\n4. Update Stock\n");
        printf("5. Daily Sales Report\n6. Top Sellers\n7. Settings (GST)\n8. Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) break;

        switch (ch) {
        case 1:
            printf("1.All  2.Veg  3.Non-Veg : ");
            if (scanf("%d", &f) != 1) f = 1;
            displayMenu(menu, n, f == 2 ? 'V' : f == 3 ? 'N' : 'A');
            break;
        case 2: {
            Order o; Customer c; float sub, disc, gst, total;
            displayMenu(menu, n, 'A');
            takeOrder(menu, n, &o, &c);
            if (o.count == 0) { printf("No items ordered. Order cancelled.\n"); break; }
            o.orderNo = nextOrderNo();
            o.custId = c.custId = 100 + o.orderNo;
            strcpy(o.custName, c.name);
            total = calculateBill(menu, &o, &sub, &disc, &gst);
            splitBill(total);
            recordPayment(&o, sub, disc, gst, total);
            saveOrder(&o);
            saveMenu(menu, n);
            break;
        }
        case 3: addFoodItem(menu, &n); break;
        case 4: updateStock(menu, n); break;
        case 5: generateSalesReport(); showLowStock(menu, n); break;
        case 6: showTopSellers(menu, n); break;
        case 7: changeSettings(); break;
        case 8: printf("Thank you! Visit again.\n"); break;
        default: printf("Invalid choice\n");
        }
    } while (ch != 8);
    return 0;
}
