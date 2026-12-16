#include <stdio.h>
#include <stdlib.h>
struct node
{
    int coeff;
    int power;
    struct node *next;
};
typedef struct node NODE;
NODE *createHeader()
{
    NODE *head = (NODE *)malloc(sizeof(NODE));
    head->coeff = 0;
    head->power = -1;
    head->next = head;
    return head;
}
void insertTerm(NODE *head, int coeff, int power)
{
    NODE *newnode, *temp;
    newnode = (NODE *)malloc(sizeof(NODE));
    newnode->coeff = coeff;
    newnode->power = power;
    temp = head;
    while (temp->next != head)
        temp = temp->next;
    temp->next = newnode;
    newnode->next = head;
}
void readPoly(NODE *head)
{
    int degree, coeff, i;
    printf("Enter degree of polynomial: ");
    scanf("%d", &degree);
    for (i = degree; i >= 0; i--)
    {
        printf("Enter coefficient of x^%d: ", i);
        scanf("%d", &coeff);
        if (coeff != 0)
            insertTerm(head, coeff, i);
    }
}
void displayPoly(NODE *head)
{
    NODE *temp = head->next;
    int first = 1;
    if (temp == head)
    {
        printf("0");
        return;
    }
    while (temp != head)
    {
        if (!first && temp->coeff > 0)
            printf(" + ");
        else if (!first && temp->coeff < 0)
            printf(" - ");
        if (first && temp->coeff < 0)
            printf("-");
        if (abs(temp->coeff) != 1 || temp->power == 0)
            printf("%d", abs(temp->coeff));
        if (temp->power > 0)
        {
            printf("x");
            if (temp->power > 1)
                printf("^%d", temp->power);
        }
        first = 0;
        temp = temp->next;
    }
    printf("\n");
}
NODE *addPoly(NODE *p1, NODE *p2)
{
    NODE *sum = createHeader();
    NODE *a = p1->next;
    NODE *b = p2->next;
    int coeff, power;
    while (a != p1 && b != p2)
    {
        if (a->power == b->power)
        {
            coeff = a->coeff + b->coeff;
            power = a->power;
            if (coeff != 0)
                insertTerm(sum, coeff, power);
            a = a->next;
            b = b->next;
        }
        else if (a->power > b->power)
        {
            insertTerm(sum, a->coeff, a->power);
            a = a->next;
        }
        else
        {
            insertTerm(sum, b->coeff, b->power);
            b = b->next;
        }
    }
    while (a != p1)
    {
        insertTerm(sum, a->coeff, a->power);
        a = a->next;
    }
    while (b != p2)
    {
        insertTerm(sum, b->coeff, b->power);
        b = b->next;
    }
    return sum;
}
int main()
{
    NODE *POLY1, *POLY2, *POLYSUM;
    POLY1 = createHeader();
    POLY2 = createHeader();
    printf("Enter POLY1:\n");
    readPoly(POLY1);
    printf("\nEnter POLY2:\n");
    readPoly(POLY2);
    printf("\nPOLY1 = ");
    displayPoly(POLY1);
    printf("POLY2 = ");
    displayPoly(POLY2);
    POLYSUM = addPoly(POLY1, POLY2);
    printf("POLYSUM = ");
    displayPoly(POLYSUM);
    return 0;
}
