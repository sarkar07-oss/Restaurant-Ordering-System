#include <stdio.h>

#define MAX_ITEMS 8
#define MAX_ORDERS 1000

typedef struct
{
    int id;
    char name[30];
    float price;
} MenuItem;

typedef struct
{
    char name[30];
    int quantity;
    float price;
} Order;

void displayMenu(MenuItem menu[], int count)
{
    printf("\n -- UU Restaurant Menu -- \n\n");
    for (int i = 0; i < count; i++)
    {
        printf("%d. %s - %.2f TK\n", menu[i].id, menu[i].name, menu[i].price);
    }
    printf("0. Exit\n");
}

float takeOrder(MenuItem menu[], int count, Order orders[], int *orderCount)
{
    int choice, quantity;
    float total = 0;

    do
    {
        displayMenu(menu, count);
        printf("\nPlease enter item number to order: ");
        scanf("%d", &choice);

        if (choice > 0 && choice <= count)
        {
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            total += menu[choice - 1].price * quantity;

            
            int i;
            for (i = 0; menu[choice - 1].name[i] != '\0'; i++)
                orders[*orderCount].name[i] = menu[choice - 1].name[i];
            orders[*orderCount].name[i] = '\0';

            orders[*orderCount].quantity = quantity;
            orders[*orderCount].price = menu[choice - 1].price;
            (*orderCount)++;

            printf("%d x %s added to your order.\n", quantity, menu[choice - 1].name);
        }
        else if (choice != 0)
        {
            printf("Invalid choice! Try again.\n");
        }
    } while (choice != 0);

    return total;
}

int main()
{
    MenuItem menu[MAX_ITEMS] = {
        {1, "Burger", 150.0},
        {2, "Pizza", 250.0},
        {3, "Pasta", 200.0},
        {4, "French Fries", 100.0},
        {5, "Ice Cream", 80.0},
        {6, "Fresh Juice", 120.0},
        {7, "Coffee", 60.0},
        {8, "Coke", 40.0}};

    printf("Welcome to UU Restaurant!\n");

    Order orders[MAX_ORDERS];
    int orderCount = 0;

    float bill = takeOrder(menu, MAX_ITEMS, orders, &orderCount);

     printf("\n---------------- BILL ----------------\n");
    printf("%-20s %-10s %-10s\n", "Item", "Qty", "Price(TK)");
    printf("--------------------------------------\n");

    for (int i = 0; i < orderCount; i++)
    {
        printf("%-20s %-10d %-10.2f\n", orders[i].name, orders[i].quantity,
               orders[i].price * orders[i].quantity);
    }

    printf("--------------------------------------\n");
    printf("Total Bill: %.2f TK\n", bill);
    printf("--------------------------------------\n");
    printf("Thank you..!\n");

    return 0;
}
