#include <stdio.h>

int main() {
    int choice;
    int total;
    int Chicken_Pastil, Chicken_Pastil_Spicy;
    int Beef_Pater, Beef_Pater_Spicy;
    int Tuna_Pater, Tuna_Pater_Spicy;
    char next;

    printf("\nNoril's Pateran\n");

    do {
        total = 0;
        Chicken_Pastil = Chicken_Pastil_Spicy = 0;
        Beef_Pater = Beef_Pater_Spicy = 0;
        Tuna_Pater = Tuna_Pater_Spicy = 0;

        printf("\nNew Order\n");

        do {
            printf("\nMenu:\n");
            printf("1. Chicken Pastil - P30.00\n");
            printf("2. Chicken Pastil (Spicy) - P35.00\n");
            printf("3. Beef Pater - P35.00\n");
            printf("4. Beef Pater (Spicy) - P40.00\n");
            printf("5. Tuna Pater - P40.00\n");
            printf("6. Tuna Pater (Spicy) - P45.00\n");
            printf("7. Checkout\n");
            printf("Select item (1-7): ");
            scanf("%d", &choice);

            switch(choice) {
                case 1:
                    total += 30;
                    Chicken_Pastil++;
                    printf("You added Chicken Pastil (Regular).\n");
                    break;
                case 2:
                    total += 35;
                    Chicken_Pastil_Spicy++;
                    printf("You added Chicken Pastil (Spicy).\n");
                    break;
                case 3:
                    total += 35;
                    Beef_Pater++;
                    printf("You added Beef Pater (Regular).\n");
                    break;
                case 4:
                    total += 40;
                    Beef_Pater_Spicy++;
                    printf("You added Beef Pater (Spicy).\n");
                    break;
                case 5:
                    total += 40;
                    Tuna_Pater++;
                    printf("You added Tuna Pater (Regular).\n");
                    break;
                case 6:
                    total += 45;
                    Tuna_Pater_Spicy++;
                    printf("You added Tuna Pater (Spicy).\n");
                    break;
                case 7:
                    printf("\nChecking out...\n");
                    break;
                default:
                    printf("Invalid choice. Please try again.\n");
            }
        } while(choice != 7);

        printf("\nTotal Order:\n");
        if (Chicken_Pastil > 0) printf("%d x Chicken Pastil (Regular)\n", Chicken_Pastil);
        if (Chicken_Pastil_Spicy > 0) printf("%d x Chicken Pastil (Spicy)\n", Chicken_Pastil_Spicy);
        if (Beef_Pater > 0) printf("%d x Beef Pater (Regular)\n", Beef_Pater);
        if (Beef_Pater_Spicy > 0) printf("%d x Beef Pater (Spicy)\n", Beef_Pater_Spicy);
        if (Tuna_Pater > 0) printf("%d x Tuna Pater (Regular)\n", Tuna_Pater);
        if (Tuna_Pater_Spicy > 0) printf("%d x Tuna Pater (Spicy)\n", Tuna_Pater_Spicy);

        printf("Total = P%d.00\n", total);
        printf("Thank you for your order!\n");

        do {
            printf("\nProcess next order? (y/n): ");
            scanf(" %c", &next);

            if (!(next == 'y' || next == 'Y' || next == 'n' || next == 'N')) {
                printf("Invalid input! Please enter 'y' or 'n'.\n");
            }

        } while(!(next == 'y' || next == 'Y' || next == 'n' || next == 'N'));

    } while(next == 'y' || next == 'Y');  // repeat only if y/Y

    printf("\nThank you for ordering at Noril's Pateran. Hope to see you again!\n");

    return 0;
}