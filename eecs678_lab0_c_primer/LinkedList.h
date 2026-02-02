#ifndef LINKED_LIST_H
#define LINKED_LIST_H

// Libraries
#include <stdio.h>
#include <stdlib.h>

/* 
 * Linked List Node Definition:
 * In C, structs serve a similar purpose to classes in other languages like Python,
 * but without methods or inheritance. Structs are user-defined data types that
 * allow you to combine primary data types of different kinds.
 * 
 * Structs are particularly useful when you need to group data that belongs together,
 * making the code more modular and understandable. For example, a linked list node
 * contains data and a pointer to the next node, forming a chain.
 * 
 * Here's how you define a struct for a linked list node:
 * - `int data`: holds the integer data for this node.
 * - `struct Node* next`: is a pointer to the next node in the list, or NULL if there is no next node.
 * 
 * This structure is fundamental in creating linked lists in languages like C where
 * high-level abstractions such as Python's list class are not built-in.
 */

struct Node {
    int data;              // Data stored in the node
    struct Node* next;     // Pointer to the next node in the list
                            // pointer used to store address of next node in list
};

/*
 * Function: createNode
 * Description: Creates a new node for a linked list containing integer data and a pointer to the next node.
 *
 * Parameters:
 *   data - The integer data to store in the node.
 *
 * Return:
 *   A pointer to the newly created node of type 'struct Node'.
 *
 * Note:
 *   - Use 'malloc' to allocate memory for the new node.
 *   - Ensure to define the type of each variable and the function return value.
 */

static struct Node* createNode(int data)
{
    // Step 1: Allocate memory for the new node.
    // Hint: Use 'malloc(sizeof(struct Node))'.
    // Your Code Here
    //malloc allocates, resizes, and free memory at runtime. Can increase or decrease
    //array size, uninitialized, contains garbade values.
    //returns an address and is stored in newNode
    struct Node* newNode = malloc(sizeof(struct Node));

    // Step 2: Check if memory allocation was successful. Return NULL if it failed.
    // Hint: Check if newNode is NULL.
    // Your Code Here
    if (newNode == NULL){
        return NULL; 
    }

    // Step 3: Initialize the node with data and set 'next' to NULL.
    // Hint: newNode->data = data; newNode->next = NULL;
    // Your Code Here
    //goes to newNode memory address and accesses what is stored in data
    newNode->data = data;
    newNode->next = NULL; //will be end of linked list of next is NULL
    //need to do this so it is not pointing at a random address

    // Return the new node.
    // Your Code Here
    return newNode;
    // Placeholder return statement to make the function compile without filling in the details
    
}

/*
 * Function: insertAtEnd
 * Description: Appends a node with the given data to the end of the linked list.
 *
 * Parameters:
 *   head - A pointer to the head of the list.
 *   data - The integer data to be added to the list.
 *
 * Return:
 *   A pointer to the head of the list.
 *
 * Note:
 *   - If the list is empty (head is NULL), the new node becomes the head.
 *   - Otherwise, traverse to the last node and link the new node.
 */

static struct Node* insertAtEnd(struct Node* head, int data)
{
    // Step 1: Create a new node using 'createNode'. Handle NULL case if 'malloc' fails in 'createNode'.
    // Hint: Use the function 'createNode(int)' to allocate and initialize the new node.
    // Your Code Here
    struct Node* newNode = createNode(data);
    // Step 2: Check if the list is empty.
    // Hint: If head is NULL, assign the new node to head.
    // Your Code Here
    if (head == NULL){
        head = newNode; //address stored in newNode is copied into head
        return head;
    }

    // Step 3: If the list is not empty, traverse to the last node.
    // Hint: Use a loop to find the last node (where next is NULL).
    // Your Code Here
    struct Node* current = head; //used for traversal, starts at first node
    while (current->next != NULL){
        current = current->next; //moves current to next node in list
    }
    // Step 4: Insert the new node at the end of the list.
    // Hint: Set the 'next' of the last node to the new node.
    // Your Code Here
    //NOT newNode = current->next;, that would only change what newNode points to

    current->next = newNode;//store address of newNode into next of current node

    // Return the head of the list.
    // Your Code Here
    return head;
    // Placeholder return statement to make the function compile without filling in the details
    
}

/*
 * Function: printList
 * Description: Prints all the elements in the linked list.
 * 
 * Parameters:
 *   head - A pointer to the head of the list.
 * 
 * Note:
 *   - Traverse the list from the head and print the data in each node.
 *   - Use a loop to go through each node until the end of the list is reached.
 */

static void printList(struct Node* head)
{
    // Step 1: Check if the list is empty.
    // Hint: If head is NULL, print "The list is empty."
    // Your Code Here
    if (head == NULL){
        printf("The list is empty.\n");
        return;
    }
    // Step 2: Traverse the list starting from the head.
    // Hint: Use a while loop; continue until the current node is NULL.
    // Your Code Here
    struct Node* current = head; //traverse list with current pointer
    while (current != NULL){
       

    // Step 3: Print the data of each node.
    // Hint: Access the data of the node using the arrow operator (->).
    // Your Code Here
        printf("%d -> ", current->data);
   
    // Step 4: Move to the next node.
        current = current->next;
    }
    // Hint: Update the current node pointer to the next node in the list.
    // Your Code Here
}

/*
 * Function: deleteList
 * Description: Frees all the nodes in the linked list to prevent memory leaks.
 *
 * Parameters:
 *   head - A pointer to the head of the list which will be set to NULL after deletion.
 *
 * Note:
 *   - It's important to free the nodes to release the allocated memory, a key responsibility in C.
 *   - Use a loop to traverse the list, freeing each node one at a time.
 */

static void deleteList(struct Node** head)
{
    //pointer to the pointer to the first node, can change head, need to set head to null after deleting
    // Step 1: Declare a pointer to hold the current node and a temporary node.
    // Hint: Use two pointers, one for the current node and another to hold the next node temporarily.
    // Your Code Here
    struct Node* current = *head; //pointer to the head point, starts at first node
    struct Node* temp = NULL;

    // Step 2: Traverse the list and free each node.
    // Hint: Use a loop. For each node, before freeing it, save the reference to the next node.
    // Your Code Here
    while (current != NULL){
        temp = current->next; //saves next node before freeing current one, if other way around we would
                                //loose the next pointer and break list
        free(current); //returns the memory of current node 
        current = temp; //if switched, it would point to node that was set free
    }

    // Step 3: After all nodes are freed, set the head to NULL to indicate the list is empty.
    // Hint: It is crucial to reset the head pointer to NULL after freeing the nodes to avoid dangling pointers.
    // Your Code Here
    *head = NULL; //sets head pointer to NULL, head = NULL would only set a copy of the pointer to NULL, still points to free memory
}



#endif
