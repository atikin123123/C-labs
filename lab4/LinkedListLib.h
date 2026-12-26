#ifndef LINKED_LIST_LIB_H
#define LINKED_LIST_LIB_H

typedef struct Node
{
  int data;
  struct Node *next;
} Node;

typedef struct LinkedList
{
  int size;
  struct Node *head;
  struct Node *tail;
} LinkedList;

void printLinkedList(struct LinkedList *list);
struct LinkedList *init();
int addElement(struct LinkedList *list, int value);
int addManyElements(struct LinkedList *list, int count, ...);
int removeElement(struct LinkedList *list, int index);
struct LinkedList *sort(struct LinkedList *list);


#endif