#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *t2 = tail2;
    int shift = 0;

    while (t2 != NULL)
    {
        node *t1 = tail1;
        node *headProd = NULL, *tailProd = NULL;
        int carry = 0;

        // Multiply t2->data with all digits of list 1
        while (t1 != NULL || carry != 0)
        {
            int prod = carry;
            if (t1 != NULL)
            {
                prod += (t1->data) * (t2->data);
                t1 = t1->prev;
            }
            carry = prod / 10;
            prod = prod % 10;

            insert_first(&headProd, &tailProd, prod);
        }

        // Append '0' shift padding for position
        for (int i = 0; i < shift; i++)
        {
            insert_last(&headProd, &tailProd, 0);
        }

        // Accumulate result into main output list
        if (*headR == NULL)
        {
            *headR = headProd;
            *tailR = tailProd;
        }
        else
        {
            node *headTemp = NULL, *tailTemp = NULL;
            addition(*tailR, tailProd, &headTemp, &tailTemp);

            delete_list(headR, tailR);
            delete_list(&headProd, &tailProd);

            *headR = headTemp;
            *tailR = tailTemp;
        }

        t2 = t2->prev;
        shift++;
    }
}