#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *llink, *rlink;
};

struct node *head;

void dinsert(struct node *node, struct node *newnode)
{
    newnode->rlink = node->rlink;
    newnode->llink = node;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}

void ddelete(struct node *node, struct node *deleted)
{
    if (deleted == head)
    {
        printf("Cannot delete head node\n");
        return;
    }

    if (deleted == head)
        return;

    node = deleted->llink;
    node->rlink = deleted->rlink;
    deleted->rlink->llink = node;
    printf("Deleted: %d\n", deleted->data);
    free(deleted);
}

void display()
{
    struct node *temp;

    printf("Forward: ");
    temp = head->rlink;

    while (temp != head)
    {
        printf("%d ", temp->data);
        temp = temp->rlink;
    }

    printf("\nBackward: ");
    temp = head->llink;

    while (temp != head)
    {
        printf("%d ", temp->data);
        temp = temp->llink;
    }
    printf("\n");
}

int verify()
{
    struct node *ptr = head;

    do
    {
        if (ptr != ptr->llink->rlink ||
            ptr != ptr->rlink->llink)
            return 0;

        ptr = ptr->rlink;
    } while (ptr != head);

    return 1;
}

struct node *create(int value)
{
    struct node *newnode =
        (struct node *)malloc(sizeof(struct node));

    newnode->data = value;
    newnode->llink = newnode->rlink = NULL;
    return newnode;
}

int main()
{
    struct node *temp, *p;

    head = create(0);
    head->llink = head->rlink = head;

    dinsert(head, create(10));
    dinsert(head->llink, create(20));
    dinsert(head->llink, create(30));

    printf("After inserting 10, 20, 30:\n");
    display();

    p = head->rlink;
    dinsert(p->rlink, create(25));

    printf("\nAfter inserting 25 after 20:\n");
    display();

    p = head->rlink;
    while (p != head && p->data != 20)
        p = p->rlink;

    if (p != head)
        ddelete(p, p);

    printf("\nAfter deleting 20:\n");
    display();

    printf("\nTrying to delete head:\n");
    ddelete(head, head);

    printf("\nVerification: %s\n",
           verify() ? "Valid" : "Invalid");

    while (head->rlink != head)
        ddelete(head->rlink, head->rlink);

    printf("\nAfter deleting everything:\n");
    display();

    printf("Verification: %s\n",
           verify() ? "Valid" : "Invalid");

    free(head);
    return 0;
}

