#include <stdio.h>

struct product
{
    int id, qty;
    char name[20];
    float price, total;
};

int main()
{
    struct product p;
    FILE *fp;
    int i, search_id, found = 0;
    float bill = 0;

    /* Writing product details to file */
    fp = fopen("product.dat", "wb");

    for (i = 0; i < 5; i++)
    {
        printf("\nEnter Product %d Details\n", i + 1);

        printf("Product ID: ");
        scanf("%d", &p.id);

        printf("Product Name: ");
        scanf("%s", p.name);

        printf("Quantity: ");
        scanf("%d", &p.qty);

        printf("Price: ");
        scanf("%f", &p.price);

        p.total = p.qty * p.price;

        fwrite(&p, sizeof(p), 1, fp);
    }
    fclose(fp);

    /* Reading and displaying data */
    fp = fopen("product.dat", "rb");

    printf("\n--------------------------------------------------\n");
    printf("ID\tName\tQty\tPrice\tTotal\n");
    printf("--------------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp))
    {
        printf("%d\t%s\t%d\t%.2f\t%.2f\n",
               p.id, p.name, p.qty, p.price, p.total);
        bill += p.total;
    }

    printf("--------------------------------------------------\n");
    printf("Total Bill = %.2f\n", bill);
    fclose(fp);

    /* Searching product by ID */
    printf("\nEnter Product ID to search: ");
    scanf("%d", &search_id);

    fp = fopen("product.dat", "rb");
    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.id == search_id)
        {
            printf("\nProduct Found\n");
            printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\nTotal: %.2f\n",
                   p.id, p.name, p.qty, p.price, p.total);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nProduct not found\n");

    fclose(fp);
    return 0;
}