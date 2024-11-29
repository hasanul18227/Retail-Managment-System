#include <stdio.h>
#include <string.h>

// Structure to hold product details
typedef struct
{
    char name[100];
    char category[50];
    float buyPrice;
    float sellPrice;
    int stockQuantity;
} Product;

// Global variables
Product products[100];
int productCount = 0;
float totalProfit = 0.0;

// Function declarations
int login();
void loadProductsFromFile();
void saveProductsToFile();
void addProduct();
void searchProducts();
void displayProducts();
void sellProducts();
void updateStock();
void trackSales();
void deleteProduct();
void returnProducts();

// Main function
int main()
{
    int choice;

    printf("==== Retail Shop Management ====\n");

    if (!login())
    {
        printf("Invalid login! Exiting program...\n");
        return 0;
    }

    loadProductsFromFile(); // Load products from file on startup

    while (1)
    {
        printf("\n==== Main Menu ====\n");
        printf("1. Add Product\n");
        printf("2. Search Products\n");
        printf("3. Display All Products\n");
        printf("4. Sell Product\n");
        printf("5. Update Stock\n");
        printf("6. Track Sales\n");
        printf("7. Delete Product\n");
        printf("8. Return Products\n");
        printf("9. Log Out\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addProduct();
            break;
        case 2:
            searchProducts();
            break;
        case 3:
            displayProducts();
            break;
        case 4:
            sellProducts();
            break;
        case 5:
            updateStock();
            break;
        case 6:
            trackSales();
            break;
        case 7:
            deleteProduct();
            break;
        case 8:
            returnProducts();
            break;
        case 9:
            printf("Logging out...\n");
            saveProductsToFile(); // Save data on exit
            return 0;
        default:
            printf("Invalid choice! Try again.\n");
        }
    }
}

// Function to handle user login
int login()
{
    char username[50], password[50];
    printf("LOGIN:\n");
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);
    return (strcmp(username, "Hasanul") == 0 && strcmp(password, "18227") == 0);
}

// Function to load products from a file
void loadProductsFromFile()
{
    FILE *file = fopen("products.txt", "r");
    if (file == NULL)
    {
        printf("No existing data found. Starting fresh.\n");
        return;
    }

    productCount = 0;
    while (fscanf(file, "%[^,],%[^,],%f,%f,%d\n",
                  products[productCount].name,
                  products[productCount].category,
                  &products[productCount].buyPrice,
                  &products[productCount].sellPrice,
                  &products[productCount].stockQuantity) == 5)
    {
        productCount++;
        if (productCount >= 100)
        {
            printf("Warning: Maximum product limit reached.\n");
            break;
        }
    }
    fclose(file);
    printf("Loaded %d products from file successfully.\n", productCount);
}

// Function to save products to a file
void saveProductsToFile()
{
    FILE *file = fopen("products.txt", "w");
    if (file == NULL)
    {
        perror("Error saving data to file");
        return;
    }

    for (int i = 0; i < productCount; i++)
    {
        fprintf(file, "%d\n",i+1);      
        fprintf(file, "Name:%s\n",products[i].name);
        fprintf(file, "Category:%s\n",products[i].category);
        fprintf(file, "Buy Price:%.2f\n",products[i].buyPrice);
        fprintf(file, "Sell prize:%.2f\n",products[i].sellPrice);
        fprintf(file, "Stock quantity:%d\n",products[i].stockQuantity);        
    }
    fclose(file);
    printf("Data saved to file successfully.\n");
}

// Function to add a product
void addProduct()
{
    if (productCount >= 100)
    {
        printf("Product inventory is full!\n");
        return;
    }

    Product newProduct;
    printf("Enter product name: ");
    getchar();
    fgets(newProduct.name, sizeof(newProduct.name), stdin);
    newProduct.name[strcspn(newProduct.name, "\n")] = 0;

    printf("Enter category: ");
    fgets(newProduct.category, sizeof(newProduct.category), stdin);
    newProduct.category[strcspn(newProduct.category, "\n")] = 0;

    printf("Enter buy price: ");
    scanf("%f", &newProduct.buyPrice);

    printf("Enter sell price: ");
    scanf("%f", &newProduct.sellPrice);

    printf("Enter stock quantity: ");
    scanf("%d", &newProduct.stockQuantity);

    products[productCount++] = newProduct;
    printf("Product added successfully!\n");
    saveProductsToFile();
}

// Function to search for products
void searchProducts()
{
    char query[100];
    printf("Enter product name or category to search: ");
    getchar();
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = 0;

    printf("Search Results:\n");
    for (int i = 0; i < productCount; i++)
    {
        if (strstr(products[i].name, query) || strstr(products[i].category, query))
        {
            printf("Name: %s\n", products[i].name);
            printf("Category: %s\n", products[i].category);
            printf("Sell Price: %.2f\n", products[i].sellPrice);
            printf("Stock: %d\n", products[i].stockQuantity);
        }
    }
}

// Function to display all products
void displayProducts()
{
    printf("Product Inventory:\n");
    for (int i = 0; i < productCount; i++)
    {
        printf("%d. Name: %s\n", i + 1, products[i].name);
        printf("Category: %s\n", products[i].category);
        printf("Buy Price: %.2f\n", products[i].buyPrice);
        printf("Sell Price: %.2f\n", products[i].sellPrice);
        printf("Stock: %d\n", products[i].stockQuantity);
    }
}

// Function to sell products
void sellProducts()
{
    char name[100];
    char phoneNumber[15];
    int quantity;

    printf("Enter product name to sell: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < productCount; i++)
    {
        if (strcmp(products[i].name, name) == 0)
        {
            printf("Enter quantity to sell: ");
            scanf("%d", &quantity);

            if (quantity > products[i].stockQuantity)
            {
                printf("Not enough stock available!\n");
                return;
            }

            getchar(); // Clear the input buffer
            printf("Enter customer phone number: ");
            fgets(phoneNumber, sizeof(phoneNumber), stdin);
            phoneNumber[strcspn(phoneNumber, "\n")] = 0;

            float totalPrice = quantity * products[i].sellPrice;
            totalProfit += totalPrice - (quantity * products[i].buyPrice);

            printf("Total price for %d units of %s is %.2f\n", quantity, products[i].name, totalPrice);

            // Payment options
            printf("Select payment method:\n");
            printf("1. Cash\n");
            printf("2. Card\n");
            printf("3. Mobile Payment\n");
            printf("Enter your choice: ");
            int paymentChoice;
            scanf("%d", &paymentChoice);

            switch (paymentChoice)
            {
            case 1:
                printf("Payment successful via Cash.\n");
                break;
            case 2:
                printf("Payment successful via Card.\n");
                break;
            case 3:
                printf("Payment successful via Mobile Payment.\n");
                break;
            default:
                printf("Invalid payment method! Sale canceled.\n");
                return;
            }

            products[i].stockQuantity -= quantity;
            printf("Sold %d units of %s for %.2f\n", quantity, products[i].name, totalPrice);
            printf("Customer Phone Number: %s\n", phoneNumber);

            saveProductsToFile();
            return;
        }
    }
    printf("Product not found!\n");
}



// Function to update stock quantity
void updateStock()
{
    char name[100];
    int newQuantity;
    printf("Enter product name to update: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < productCount; i++)
    {
        if (strcmp(products[i].name, name) == 0)
        {
            printf("Enter new stock quantity: ");
            scanf("%d", &newQuantity);
            products[i].stockQuantity = newQuantity;
            printf("Updated stock quantity for %s to %d\n", products[i].name, newQuantity);
            saveProductsToFile();
            return;
        }
    }
    printf("Product not found!\n");
}

// Function to track total sales profit
void trackSales()
{
    printf("Total profit: %.2f\n", totalProfit);
}

// Function to delete a product
void deleteProduct()
{
    char name[100];
    printf("Enter product name to delete: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < productCount; i++)
    {
        if (strcmp(products[i].name, name) == 0)
        {
            for (int j = i; j < productCount - 1; j++)
            {
                products[j] = products[j + 1];
            }
            productCount--;
            printf("Product '%s' deleted successfully!\n", name);
            saveProductsToFile();
            return;
        }
    }
    printf("Product not found!\n");
}

// Function to handle product returns
void returnProducts()
{
    char name[100];
    int quantity;
    printf("Enter product name to return: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < productCount; i++)
    {
        if (strcmp(products[i].name, name) == 0)
        {
            printf("Enter quantity to return: ");
            scanf("%d", &quantity);
            products[i].stockQuantity += quantity;
            printf("Returned %d units of %s\n", quantity, products[i].name);
            saveProductsToFile();
            return;
        }
    }
    printf("Product not found!\n");
}
