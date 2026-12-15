/* Implementation of the linked list functions...LIFO stack
    1. allocates and initializes a new linked list structure
    2. inserts a new node containing the provided data at the front of the list
    3. removes and returns the data from the first node of the list, if it exists
    4. checks if the list is empty by verifying if the head pointer is NULL
    5. frees all nodes in the list and optionally calls a provided function to free the data contained in each node
 */
 

#include <stdio.h>
#include <stdlib.h>
#include "linkedlist.h"
 


/*Allocate a new empty list*/
LinkedList *createList(void) {

    LinkedList *list;
 
    list = (LinkedList*) malloc(sizeof(LinkedList));
    if (list != NULL)   {

        list->head = NULL;
        list->count = 0;
    }
    return list;
}
 
/* Push: 
    - create a new node
    - point its next at the old head
    - then make the new node the head. 
 */
void insertFirst(LinkedList *list, void *data) {

    LinkedListNode *newNode;
 
    if (list != NULL) {

        newNode = (LinkedListNode*) malloc(sizeof(LinkedListNode));

        if (newNode != NULL) {
            
            newNode->data = data;
            newNode->next = list-> head;
            list-> head = newNode;
            list-> count++;
        }
    }
}
 

/* Pop:
    - detach head
    - return its data
    - free the node 
*/
void *removeFirst(LinkedList *list) {

    void *data = NULL;
    LinkedListNode *oldHead;
 
    if ( (list != NULL) && (list->head != NULL) ) {

        oldHead = list-> head;
        data = oldHead-> data;
        list->head = oldHead-> next;
        list->count--;
        free(oldHead);
    }
    return data;
}

 
/*Empty when head is NUL*/
int isEmpty(LinkedList *list) {

    int empty = 1;
 
    if ( (list != NULL) && (list->head != NULL) ) {

        empty = 0;
    }
    return empty;
}
 


/* Traverse the list:
    - free each data using the caller's
    - freeData function pointer
    - then free each node
    - and then the list itself
*/
void freeList(LinkedList *list, void (*freeData)(void*)) {

    LinkedListNode *current;
    LinkedListNode *nextNode;
 
    if (list != NULL) {

        current = list-> head;
        
        while (current != NULL) {

            nextNode = current->next;

            if ( (freeData != NULL) && (current->data != NULL) ) {

                freeData(current-> data);
            }
            free(current);
            current = nextNode;
        }
        free(list);
    }
}
 