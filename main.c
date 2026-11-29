#include "apc.h"

int main(int argc, char *argv[])
{
    if (cla_validation(argc, argv) == FAILURE)
    {
        printf("Invalid Command Line Arguments\n");
        return FAILURE;
    }

    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    // Detect signs
    int sign1 = (argv[1][0] == '-') ? -1 : 1;
    int sign2 = (argv[3][0] == '-') ? -1 : 1;

    // Create 2 lists of operands
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);

    // Remove pre zeros
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    char oper = argv[2][0];

    switch (oper)
    {
        case '+':
        {
            if (sign1 == sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                if (sign1 == -1)
                {
                    printf("-");
                }
            }
            else
            {
                int comp = compare_list(head1, head2);
                if (comp == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    if (sign1 == -1) printf("-");
                }
                else if (comp == OPERAND2)
                {
                    subtraction(tail2, tail1, &headR, &tailR);
                    if (sign2 == -1) printf("-");
                }
                else
                {
                    insert_first(&headR, &tailR, 0);
                }
            }
            break;
        }

        case '-':
        {
            if (sign1 != sign2)
            {
                addition(tail1, tail2, &headR, &tailR);
                if (sign1 == -1) printf("-");
            }
            else
            {
                int comp = compare_list(head1, head2);
                if (comp == OPERAND1)
                {
                    subtraction(tail1, tail2, &headR, &tailR);
                    if (sign1 == -1) printf("-");
                }
                else if (comp == OPERAND2)
                {
                    subtraction(tail2, tail1, &headR, &tailR);
                    if (sign1 == 1) printf("-");
                }
                else
                {
                    insert_first(&headR, &tailR, 0);
                }
            }
            break;
        }

        case 'x':
        case 'X':
        {
            multiplication(tail1, tail2, &headR, &tailR);
            if (sign1 != sign2 && (headR != NULL && headR->data != 0))
            {
                printf("-");
            }
            break;
        }

        case '/':
        {
            division(head1, head2, &headR, &tailR);
            if (sign1 != sign2 && (headR != NULL && headR->data != 0))
            {
                printf("-");
            }
            break;
        }

        default:
            printf("Invalid operator\n");
            return FAILURE;
    }

    // Print result and cleanup
    print_list(headR);

    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return 0;
}