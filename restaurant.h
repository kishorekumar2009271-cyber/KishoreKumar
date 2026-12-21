#ifndef RESTAURANT_H
#define RESTAURANT_H
#include <stdio.h>
#include <string.h>

#define MAXMENU 100
#define MAXI 20
#define MENU_FILE  "menu.dat"
#define ORDER_FILE "orders.dat"
#define BILL_FILE  "bills.txt"

/* ---------- Structures ---------- */
typedef struct { int id; char name[30]; float price; int stock; char type; } FoodItem; /* type: 'V' veg, 'N' non-veg */
typedef struct { int custId; char name[30]; char phone[15]; } Customer;
typedef struct { int orderNo; int custId; char custName[30]; int itemId[MAXI]; int qty[MAXI]; int count; } Order;

/* ---------- Union: alternative payment information ---------- */
typedef union { char cash[10]; char cardLast4[5]; char upiRef[25]; } PaymentInfo;

/* ---------- extern: shared restaurant settings (defined in main.c) ---------- */
extern float gstRate;
extern char restaurantName[];

/* Module 1 - menu.c */
int  initMenu(FoodItem *m);
int  loadMenu(FoodItem *m);
void saveMenu(FoodItem *m, int n);
void displayMenu(FoodItem *m, int n, char filter);
void addFoodItem(FoodItem *m, int *n);
void updateStock(FoodItem *m, int n);

/* Module 2 - order.c */
int  nextOrderNo(void);
int  placeOrder(FoodItem *m, int n, Order *o, int id, int q);
int  cancelItem(FoodItem *m, int n, Order *o, int id);
void takeOrder(FoodItem *m, int n, Order *o, Customer *c);
void saveOrder(Order *o);

/* Module 3 - billing.c */
float calculateBill(FoodItem *m, Order *o, float *subOut, float *discOut, float *gstOut);
void  splitBill(float total);
void  recordPayment(Order *o, float sub, float disc, float gst, float total);

/* Module 4 - report.c */
void generateSalesReport(void);
void showTopSellers(FoodItem *m, int n);
void showLowStock(FoodItem *m, int n);
void changeSettings(void);
#endif
