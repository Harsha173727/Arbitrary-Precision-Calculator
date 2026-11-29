#include "apc.h"

void division(node *head1, node *head2, node **headR, node **tailR)
{
    // Check division by zero
    if (head2->data == 0 && head2->next == NULL)
    {
        printf("Error: Division by zero\n");
        return;
    }

    int comp = compare_list(head1, head2);
    if (comp == OPERAND2)
    {
        insert_first(headR, tailR, 0);
        return;
    }

    // Temporary list holding working dividend
    node *headDiv = NULL, *tailDiv = NULL;
    node *temp = head1;
    while (temp != NULL)
    {
        insert_last(&headDiv, &tailDiv, temp->data);
        temp = temp->next;
    }

    // Find tail pointer for head2
    node *tail2 = head2;
    while (tail2->next != NULL)
    {
        tail2 = tail2->next;
    }

    long count = 0;
    while (compare_list(headDiv, head2) != OPERAND2)
    {
        node *headSub = NULL, *tailSub = NULL;
        subtraction(tailDiv, tail2, &headSub, &tailSub);

        delete_list(&headDiv, &tailDiv);
        headDiv = headSub;
        tailDiv = tailSub;

        count++;
    }

    delete_list(&headDiv, &tailDiv);

    // Convert count to result linked list
    if (count == 0)
    {
        insert_first(headR, tailR, 0);
    }
    else
    {
        while (count > 0)
        {
            insert_first(headR, tailR, count % 10);
            count /= 10;
        }
    }
}