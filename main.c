#include <stdio.h>
#include <string.h>

#define MAX 100

struct Date
{
    int d;
    int m;
    int y;
};

struct Drug
{
    int id;
    char name[50];
    struct Date exp;
    float price;
    int qty;
};

int isExp(struct Date exp, struct Date cur)
{
    if (exp.y < cur.y)
    {
        return 1;
    }
    if (exp.y == cur.y && exp.m < cur.m)
    {
        return 1;
    }
    if (exp.y == cur.y && exp.m == cur.m && exp.d < cur.d)
    {
        return 1;
    }
    return 0;
}

void addDrug(struct Drug *inv, int *cnt)
{
    if (*cnt >= MAX)
    {
        printf("Inventory full.\n");
        return;
    }

    struct Drug *p = &inv[*cnt];

    printf("Enter Drug ID: ");
    scanf("%d", &p->id);
    printf("Enter Drug Name: ");
    scanf(" %[^\n]", p->name);
    printf("Enter Expiry Date (DD MM YYYY): ");
    scanf("%d %d %d", &p->exp.d, &p->exp.m, &p->exp.y);
    printf("Enter Price: ");
    scanf("%f", &p->price);
    printf("Enter Stock Quantity: ");
    scanf("%d", &p->qty);

    (*cnt)++;
    printf("Drug added successfully.\n");
}

void showAll(struct Drug *inv, int cnt)
{
    if (cnt == 0)
    {
        printf("No drugs in inventory.\n");
        return;
    }

    printf("\n%-6s %-20s %-12s %-10s %-8s\n", "ID", "Name", "Expiry", "Price", "Stock");
    for (int i = 0; i < cnt; i++)
    {
        struct Drug *p = &inv[i];
        printf("%-6d %-20s %02d/%02d/%04d   %-10.2f %-8d\n",
               p->id, p->name, p->exp.d, p->exp.m, p->exp.y, p->price, p->qty);
    }
}

void alertExp(struct Drug *inv, int cnt, struct Date cur)
{
    int found = 0;
    printf("\n--- Expired Drugs Alert ---\n");
    for (int i = 0; i < cnt; i++)
    {
        struct Drug *p = &inv[i];
        if (isExp(p->exp, cur))
        {
            printf("ALERT: [ID: %d] %s expired on %02d/%02d/%04d (Stock: %d)\n",
                   p->id, p->name, p->exp.d, p->exp.m, p->exp.y, p->qty);
            found = 1;
        }
    }
    if (!found)
    {
        printf("No expired drugs found.\n");
    }
}

void restock(struct Drug *inv, int cnt)
{
    int id, add;
    printf("Enter Drug ID to restock: ");
    scanf("%d", &id);

    for (int i = 0; i < cnt; i++)
    {
        struct Drug *p = &inv[i];
        if (p->id == id)
        {
            printf("Current Stock of %s: %d\n", p->name, p->qty);
            printf("Enter quantity to add: ");
            scanf("%d", &add);
            p->qty += add;
            printf("Updated Stock: %d\n", p->qty);
            return;
        }
    }
    printf("Drug ID not found.\n");
}

void dispense(struct Drug *inv, int cnt)
{
    int id, sub;
    printf("Enter Drug ID to dispense: ");
    scanf("%d", &id);

    for (int i = 0; i < cnt; i++)
    {
        struct Drug *p = &inv[i];
        if (p->id == id)
        {
            printf("Available Stock of %s: %d\n", p->name, p->qty);
            printf("Enter quantity to dispense: ");
            scanf("%d", &sub);
            if (sub <= p->qty)
            {
                p->qty -= sub;
                printf("Dispensed. Remaining Stock: %d\n", p->qty);
            }
            else
            {
                printf("Insufficient stock.\n");
            }
            return;
        }
    }
    printf("Drug ID not found.\n");
}

int main()
{
    struct Drug inv[MAX];
    struct Date cur;
    int cnt = 0, ch;

    printf("Enter Today's Date (DD MM YYYY): ");
    scanf("%d %d %d", &cur.d, &cur.m, &cur.y);

    while (1)
    {
        printf("\n1. Add Drug\n");
        printf("2. View Inventory\n");
        printf("3. Check Expired Drugs\n");
        printf("4. Restock Drug\n");
        printf("5. Dispense Drug\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &ch);

        if (ch == 1)
        {
            addDrug(inv, &cnt);
        }
        else if (ch == 2)
        {
            showAll(inv, cnt);
        }
        else if (ch == 3)
        {
            alertExp(inv, cnt, cur);
        }
        else if (ch == 4)
        {
            restock(inv, cnt);
        }
        else if (ch == 5)
        {
            dispense(inv, cnt);
        }
        else if (ch == 6)
        {
            break;
        }
        else
        {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
