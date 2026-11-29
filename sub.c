#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow = 0, diff = 0;

    while (tail1 != NULL)
    {
        int val1 = tail1->data - borrow;
        int val2 = (tail2 != NULL) ? tail2->data : 0;

        if (val1 < val2)
        {
            val1 += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        diff = val1 - val2;
        insert_first(headR, tailR, diff);

        tail1 = tail1->prev;
        if (tail2 != NULL)
        {
            tail2 = tail2->prev;
        }
    }

    remove_pre_zeros(headR);
}
