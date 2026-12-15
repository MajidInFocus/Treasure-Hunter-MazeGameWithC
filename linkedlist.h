/* Role in linkedList:
    - define the structures for the linked list and its nodes
    - declare the functions for creating, manipulating, and freeing the linked list
*/

#ifndef LINKEDLIST_H
#define LINKEDLIST_H
 
/*node data is owned by whoever pushes it*/
typedef struct LinkedListNode {

    void *data;
    struct LinkedListNode *next;

} LinkedListNode;
 

/*head == NULL means empty.*/
typedef struct {

    LinkedListNode *head;
    int count;
    
} LinkedList;
 

/*Allocate and return a new empty list*/
LinkedList *createList(void);
 
/* Push data from front of the list*/
void insertFirst(LinkedList *list, void *data);
 
/*Pop and return from the front data
 -> Returns NULL if the list is empty*/
void *removeFirst(LinkedList *list);
 
/*Return 1 if list is empty, 0 otherwise*/
int isEmpty(LinkedList *list);
 
/*Free the entire list then calls freeData(node->data) on every node*/
void freeList(LinkedList *list, void (*freeData)(void *));
 
#endif
 