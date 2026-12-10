
#include <stdio.h>

#define MONTHS 12
#define BILLS 4

int main()
{
    char *billNames[BILLS] = {
        "Electricity",
        "Water",
        "Gas",
        "Internet"
    };

    char *monthNames[MONTHS] = {
        "January", "February", "March",
        "April", "May", "June",
        "July", "August", "September",
        "October", "November", "December"
    };

    float bills[MONTHS][BILLS] = {0};
    int paid[MONTHS][BILLS] = {0};

    int choice, month, i, j;
    int highestMonth = 0, highestBill = 0;
    float highestAmount = -1;

    do
    {
        printf("\n===== UTILITY BILLS MANAGER =====\n");
        printf("1. Record Monthly Bills\n");
        printf("2. Mark Bills as Paid or Unpaid\n");
        printf("3. Compare This Month with Last Month\n");
        printf("4. Show Highest Bill of the Year\n");
        printf("5. Check 20%% Bill Increase Warning\n");
        printf("6. Display All Bills\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nEnter month number (1-12): ");
                scanf("%d", &month);

                if(month < 1 || month > 12)
                {
                    printf("Invalid month!\n");
                    break;
                }

                for(i = 0; i < BILLS; i++)
                {
                    printf("Enter %s bill amount: ",
                           billNames[i]);
                    scanf("%f", &bills[month-1][i]);
                }

                printf("Bills recorded successfully!\n");
                break;

            case 2:
                printf("\nEnter month number (1-12): ");
                scanf("%d", &month);

                if(month < 1 || month > 12)
                {
                    printf("Invalid month!\n");
                    break;
                }

                for(i = 0; i < BILLS; i++)
                {
                    printf("\n%s bill amount: %.2f\n",
                           billNames[i],
                           bills[month-1][i]);

                    printf("Enter 1 for Paid, 0 for Unpaid: ");
                    scanf("%d", &paid[month-1][i]);

                    if(paid[month-1][i] != 0 &&
                       paid[month-1][i] != 1)
                    {
                        paid[month-1][i] = 0;
                        printf("Invalid status. Set to Unpaid.\n");
                    }
                }

                printf("\nPayment status updated!\n");
                break;

            case 3:
                printf("\nEnter current month (2-12): ");
                scanf("%d", &month);

                if(month < 2 || month > 12)
                {
                    printf("Enter a month between 2 and 12.\n");
                    break;
                }

                printf("\n--- Monthly Bill Comparison ---\n");

                for(i = 0; i < BILLS; i++)
                {
                    float current = bills[month-1][i];
                    float previous = bills[month-2][i];

                    printf("\n%s\n", billNames[i]);
                    printf("Previous Month: %.2f\n", previous);
                    printf("Current Month : %.2f\n", current);

                    if(current > previous)
                        printf("Bill Increased by %.2f\n",
                               current - previous);
                    else if(current < previous)
                        printf("Bill Decreased by %.2f\n",
                               previous - current);
                    else
                        printf("No Change in Bill\n");
                }
                break;

            case 4:
                highestAmount = -1;

                for(i = 0; i < MONTHS; i++)
                {
                    for(j = 0; j < BILLS; j++)
                    {
                        if(bills[i][j] > highestAmount)
                        {
                            highestAmount = bills[i][j];
                            highestMonth = i;
                            highestBill = j;
                        }
                    }
                }

                if(highestAmount <= 0)
                {
                    printf("\nNo bills recorded yet.\n");
                }
                else
                {
                    printf("\n--- Highest Bill of the Year ---\n");
                    printf("Bill Type: %s\n",
                           billNames[highestBill]);
                    printf("Month: %s\n",
                           monthNames[highestMonth]);
                    printf("Amount: Rs. %.2f\n",
                           highestAmount);
                }
                break;

            case 5:
                printf("\n--- 20%% Bill Increase Warning ---\n");

                for(i = 1; i < MONTHS; i++)
                {
                    for(j = 0; j < BILLS; j++)
                    {
                        if(bills[i-1][j] > 0 &&
                           bills[i][j] > bills[i-1][j] * 1.20)
                        {
                            printf("\nWARNING!\n");
                            printf("%s bill increased by more than 20%%.\n",
                                   billNames[j]);
                            printf("Previous: Rs. %.2f\n",
                                   bills[i-1][j]);
                            printf("Current : Rs. %.2f\n",
                                   bills[i][j]);
                        }
                    }
                }

                printf("\nWarning check completed!\n");
                break;

            case 6:
                printf("\n--- All Monthly Bills ---\n");

                for(i = 0; i < MONTHS; i++)
                {
                    printf("\n%s\n", monthNames[i]);

                    for(j = 0; j < BILLS; j++)
                    {
                        if(bills[i][j] > 0)
                        {
                            printf("%s: Rs. %.2f | %s\n",
                                billNames[j],
                                bills[i][j],
                                paid[i][j] ? "Paid" : "Unpaid");
                        }
                    }
                }
                break;

            case 7:
                printf("\nThank you for using Utility Bills Manager!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 7);

   return 0;
}