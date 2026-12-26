#include "LinkedListLib.h"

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