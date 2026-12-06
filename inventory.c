/* Basic Inventory Management System - single file, simple arrays */
#include <stdio.h>
#include <string.h>

#define MAX 100                 /* maximum number of products */

int   id[MAX];
char  name[MAX][50];
char  category[MAX][30];
float price[MAX];
int   qty[MAX];
int   count = 0;                /* how many products we have now */

/* ---------- small helper functions ---------- */

/* read a number safely (asks again if the user types letters) */
int getInt(char *message)
{
    int value;
    printf("%s", message);
    while (scanf("%d", &value) != 1) {
        while (getchar() != '\n');          /* throw away the wrong input */
        printf("Invalid! Enter a number: ");
    }
    while (getchar() != '\n');              /* remove leftover newline */
    return value;
}

float getFloat(char *message)
{
    float value;
    printf("%s", message);
    while (scanf("%f", &value) != 1) {
        while (getchar() != '\n');
        printf("Invalid! Enter a number: ");
    }
    while (getchar() != '\n');
    return value;
}

/* read text with spaces, e.g. "Gaming Keyboard" */
void getText(char *message, char text[], int size)
{
    do {
        printf("%s", message);
        fgets(text, size, stdin);
        text[strcspn(text, "\n")] = '\0';   /* remove the newline */
        if (strlen(text) == 0)
            printf("Cannot be empty!\n");
    } while (strlen(text) == 0);
}

/* find a product by ID; returns its position or -1 */
int findProduct(int searchID)
{
    int i;
    for (i = 0; i < count; i++) {
        if (id[i] == searchID)
            return i;
    }
    return -1;
}

/* ---------- file handling ---------- */

void saveProducts()
{
    FILE *fp = fopen("inventory.txt", "w");
    int i;
    if (fp == NULL) {
        printf("Error: could not save the file!\n");
        return;
    }
    for (i = 0; i < count; i++)
        fprintf(fp, "%d|%s|%s|%.2f|%d\n", id[i], name[i], category[i], price[i], qty[i]);
    fclose(fp);
}

void loadProducts()
{
    FILE *fp = fopen("inventory.txt", "r");
    char line[200];
    if (fp == NULL)
        return;                             /* first run: no file yet */
    while (count < MAX && fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%d|%49[^|]|%29[^|]|%f|%d",
                   &id[count], name[count], category[count],
                   &price[count], &qty[count]) == 5)
            count++;
    }
    fclose(fp);
}

/* ---------- the 9 features ---------- */

void addProduct()
{
    int newID;
    if (count == MAX) {
        printf("Inventory is full!\n");
        return;
    }
    newID = getInt("Enter Product ID: ");
    if (findProduct(newID) != -1) {
        printf("This ID already exists!\n");
        return;
    }
    id[count] = newID;
    getText("Enter Product Name: ", name[count], 50);
    getText("Enter Category: ", category[count], 30);
    do {
        price[count] = getFloat("Enter Price: ");
        if (price[count] < 0) printf("Price cannot be negative!\n");
    } while (price[count] < 0);
    do {
        qty[count] = getInt("Enter Quantity: ");
        if (qty[count] < 0) printf("Quantity cannot be negative!\n");
    } while (qty[count] < 0);
    count++;
    saveProducts();
    printf("Product added!\n");
}

void displayProducts()
{
    int i;
    if (count == 0) {
        printf("No products in inventory.\n");
        return;
    }
    printf("\n%-6s %-25s %-15s %-10s %s\n", "ID", "Name", "Category", "Price", "Qty");
    for (i = 0; i < count; i++)
        printf("%-6d %-25s %-15s %-10.2f %d\n", id[i], name[i], category[i], price[i], qty[i]);
}

void searchProduct()
{
    int i = findProduct(getInt("Enter Product ID to search: "));
    if (i == -1)
        printf("Product not found!\n");
    else
        printf("ID: %d\nName: %s\nCategory: %s\nPrice: %.2f\nQuantity: %d\n",
               id[i], name[i], category[i], price[i], qty[i]);
}

void updateProduct()
{
    int i = findProduct(getInt("Enter Product ID to update: "));
    if (i == -1) {
        printf("Product not found!\n");
        return;
    }
    getText("Enter new Name: ", name[i], 50);
    getText("Enter new Category: ", category[i], 30);
    do {
        price[i] = getFloat("Enter new Price: ");
        if (price[i] < 0) printf("Price cannot be negative!\n");
    } while (price[i] < 0);
    saveProducts();
    printf("Product updated!\n");
}

void addStock()
{
    int i = findProduct(getInt("Enter Product ID: "));
    int extra;
    if (i == -1) {
        printf("Product not found!\n");
        return;
    }
    extra = getInt("Enter stock to add: ");
    if (extra <= 0) {
        printf("Stock must be more than zero!\n");
        return;
    }
    printf("Previous Quantity: %d\n", qty[i]);
    qty[i] = qty[i] + extra;
    printf("Updated Quantity: %d\n", qty[i]);
    saveProducts();
}

void recordSale()
{
    int i = findProduct(getInt("Enter Product ID: "));
    int sold;
    if (i == -1) {
        printf("Product not found!\n");
        return;
    }
    sold = getInt("Enter quantity sold: ");
    if (sold <= 0) {
        printf("Quantity must be more than zero!\n");
        return;
    }
    if (sold > qty[i]) {
        printf("Not enough stock! Only %d available.\n", qty[i]);
        return;
    }
    printf("Previous Quantity: %d\n", qty[i]);
    qty[i] = qty[i] - sold;
    printf("Remaining Quantity: %d\n", qty[i]);
    saveProducts();
}

void lowStockReport()
{
    int i, found = 0;
    printf("\nProducts with quantity 5 or less:\n");
    for (i = 0; i < count; i++) {
        if (qty[i] <= 5) {
            printf("%d  %s  (Qty: %d)\n", id[i], name[i], qty[i]);
            found = 1;
        }
    }
    if (found == 0)
        printf("No products have low stock.\n");
}

void totalValue()
{
    int i;
    float total = 0;
    for (i = 0; i < count; i++)
        total = total + price[i] * qty[i];
    printf("Total Inventory Value = %.2f\n", total);
}

void deleteProduct()
{
    int i = findProduct(getInt("Enter Product ID to delete: "));
    char answer;
    int j;
    if (i == -1) {
        printf("Product not found!\n");
        return;
    }
    printf("Delete %s? (y/n): ", name[i]);
    scanf(" %c", &answer);
    while (getchar() != '\n');
    if (answer != 'y' && answer != 'Y') {
        printf("Cancelled.\n");
        return;
    }
    for (j = i; j < count - 1; j++) {       /* move later products up by one */
        id[j] = id[j + 1];
        strcpy(name[j], name[j + 1]);
        strcpy(category[j], category[j + 1]);
        price[j] = price[j + 1];
        qty[j] = qty[j + 1];
    }
    count--;
    saveProducts();
    printf("Product deleted!\n");
}

/* ---------- main ---------- */

int main()
{
    int choice;
    loadProducts();
    do {
        printf("\n===== INVENTORY MANAGEMENT SYSTEM =====\n");
        printf("1. Add New Product\n");
        printf("2. Display All Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product Details\n");
        printf("5. Add Stock\n");
        printf("6. Record Sale\n");
        printf("7. Low Stock Report\n");
        printf("8. Total Inventory Value\n");
        printf("9. Delete Product\n");
        printf("10. Save and Exit\n");
        choice = getInt("Enter your choice: ");

        switch (choice) {
            case 1:  addProduct();      break;
            case 2:  displayProducts(); break;
            case 3:  searchProduct();   break;
            case 4:  updateProduct();   break;
            case 5:  addStock();        break;
            case 6:  recordSale();      break;
            case 7:  lowStockReport();  break;
            case 8:  totalValue();      break;
            case 9:  deleteProduct();   break;
            case 10: saveProducts(); printf("Saved. Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 10);

    return 0;
}
