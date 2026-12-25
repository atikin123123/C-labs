#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include<stdarg.h>

struct Node
{
  int data;
  struct Node *next;
};

struct LinkedList
{
  int size;
  struct Node *head;
  struct Node *tail;
};

void printLinkedList(struct LinkedList *list) {
  if (list == NULL)
  {
    return;
  }

  struct Node *ptr = list->head;
  while (ptr != NULL)
  {
    printf("%d ", ptr->data);
    ptr = ptr->next;
  }
  printf("\n");
}

struct LinkedList *init()
{

  struct LinkedList *list = malloc(sizeof(struct LinkedList));
  if (list == NULL) 
  {
    errno = ENOMEM;
    return NULL;
  }

  list->head = NULL;
  list->tail = NULL;
  list->size = 0;

  return list;
};

int addElement(struct LinkedList *list, int value)
{
  if (list == NULL)
  {
    errno = EINVAL;
    return -1;
  }

  struct Node *newNode = malloc(sizeof(struct Node));
  if (newNode == NULL) 
  {
    errno = ENOMEM;
    return -1;
  }
  
  newNode->data = value;
  newNode->next = NULL;

  // struct Node *current = list->head;
  struct Node *tail = list->tail;

  if (tail == NULL)
  {
    list->head = newNode;
    list->tail = newNode;
  } 
  else 
  {
    // while (current->next != NULL) 
    // {
    //   current = current->next;
    // }
    // current->next = newNode;
    tail->next = newNode;
    list->tail = newNode;
  }

  list->size++;

  return 0;
};

int addManyElements(struct LinkedList *list, int count, ...)
{
  va_list args;
  va_start(args, count);

  for (int i = 0; i < count; i++) 
  {
    int value = va_arg(args, int);
    addElement(list, value);
  }

  va_end(args);
  return 0;
}

int removeElement(struct LinkedList *list, int index) {
  if (list == NULL || index < 0 || index >= list->size)
  {
    errno = EINVAL;
    return -1;
  }

  struct Node *ptr = list->head;
  struct Node *removed = list->head;
  
  if (index == 0)
  {
    list->head = ptr->next;
    free(removed);
    list->size--;
    return 0;
  }

  int counter = 0;
  while (counter != index - 1) 
  {
    ptr = ptr->next;

    if (ptr->next == NULL) 
    {
      errno = EINVAL;
      return -1;
    }

    counter++;
  }
  
  if (ptr->next->next != NULL) 
  {
    removed = ptr->next;
    ptr->next = ptr->next->next;
  }
  else
  {
    ptr->next = NULL;
    removed = list->tail;
    list->tail = ptr;
  }

  free(removed);

  list->size--;

  return 0;
}

struct LinkedList *sort(struct LinkedList *list) 
{
  if (list == NULL)
  {
    errno = EINVAL;
    return NULL;
  }

  if (list->head == NULL)
  {
    list->tail = NULL;
    return list;
  }

  int swapped;
  struct Node *last = NULL;

  do
  {
    swapped = 0;
    struct Node *current = list->head;

    while (current->next != last)
    {
      if (current->data > current->next->data)
      {
        int temp = current->data;
        current->data = current->next->data;
        current->next->data = temp;
        swapped = 1;
      }

      current = current->next;
    }

    last = current;
  } while (swapped);

  return list;
}

int main() {

  struct LinkedList *list = init();

  addElement(list, 1);
  addElement(list, 2);
  addElement(list, 1);

  printLinkedList(list);

  removeElement(list, 2);

  printLinkedList(list);

  addElement(list, 10);

  printLinkedList(list);

  addManyElements(list, 10, 5, 4, 7, 2, 7, 7, 5, 3, 4, 3);

  printLinkedList(list);

  sort(list);

  printLinkedList(list);

  return 0;
}