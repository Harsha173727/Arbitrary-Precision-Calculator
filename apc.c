#include "apc.h"

int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
    {
        return FAILURE;
    }
    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }
    return SUCCESS;
}

int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
    {
        return FAILURE;
    }
    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }
    return SUCCESS;
}

void create_list(char *opr, node **head, node **tail)
{
    int i = 0;
    // Skip negative sign if present (handled at higher level if signed)
    if (opr[0] == '-' || opr[0] == '+')
    {
        i++;
    }

    while (opr[i] != '\0')
    {
        insert_last(head, tail, opr[i] - '0');
        i++;
    }
}

int list_len(node *head)
{
    int len = 0;
    while (head != NULL)
    {
        len++;
        head = head->next;
    }
    return len;
}

int compare_list(node *head1, node *head2)
{
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if (len1 > len2)
        return OPERAND1;
    if (len2 > len1)
        return OPERAND2;

    node *temp1 = head1;
    node *temp2 = head2;

    while (temp1 != NULL && temp2 != NULL)
    {
        if (temp1->data > temp2->data)
            return OPERAND1;
        if (temp2->data > temp1->data)
            return OPERAND2;
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return SAME;
}

void remove_pre_zeros(node **head)
{
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

int delete_list(node **head, node **tail)
{
    if (*head == NULL)
        return FAILURE;

    node *temp = *head;
    while (temp != NULL)
    {
        node *next = temp->next;
        free(temp);
        temp = next;
    }
    *head = NULL;
    *tail = NULL;
    return SUCCESS;
}

void print_list(node *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    node *temp = head;
    while (temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int cla_validation(int argc, char *argv[])
{
    if (argc < 4)
    {
        printf("Usage: %s <operand1> <operator> <operand2>\n", argv[0]);
        return FAILURE;
    }

    // Validate operand1 digits
    int i = (argv[1][0] == '-' || argv[1][0] == '+') ? 1 : 0;
    if (argv[1][i] == '\0') return FAILURE;
    for (; argv[1][i] != '\0'; i++)
    {
        if (argv[1][i] < '0' || argv[1][i] > '9')
            return FAILURE;
    }

    // Validate operand2 digits
    i = (argv[3][0] == '-' || argv[3][0] == '+') ? 1 : 0;
    if (argv[3][i] == '\0') return FAILURE;
    for (; argv[3][i] != '\0'; i++)
    {
        if (argv[3][i] < '0' || argv[3][i] > '9')
            return FAILURE;
    }

    return SUCCESS;
}