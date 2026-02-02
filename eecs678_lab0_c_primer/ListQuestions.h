#ifndef LIST_QUESTIONS_H
#define LIST_QUESTIONS_H

#include "LinkedList.h"
#include <stdbool.h>
/*
 * Problem: Determine if a linked list has a cycle
 *
 * Description:
 * Given the head of a linked list, determine if the list contains a cycle. A cycle occurs if a node can be
 * reached again by continuously following the `next` pointer. Internally, 'pos' is used to denote the index
 * of the node that the tail's next pointer is connected to, indicating a cycle. Note that 'pos' is not
 * accessible or passed as a parameter; it's only used for problem understanding and explanation.
 *
 * Task:
 * Implement a function to check if the given linked list has a cycle. The function should return 'true' if a
 * cycle is present and 'false' otherwise.
 *
 * Prototype:
 * bool hasCycle(struct Node *head);
 */

static bool hasCycle(struct Node *head)
{
	struct Node* slow = head; //moves one step at time
    struct Node* fast = head; //moves two steps at a time
	//if there is a cycle the fast pointer will meet the slower pointer at a node
	//if there is no cycle, fast will reach NULL
    // Loop while fast and its next exist

	//while loop: Whil slow is not at end of list, fast is not at end of list
					//and  fast->next can be accessed. returns false if these arent all met
    while (slow != NULL && fast != NULL && fast->next != NULL) {
        slow = slow->next;           // move slow 1 step
        fast = fast->next->next;     // move fast 2 steps

        // If slow and fast meet, cycle, so return true
        if (slow == fast) {
            return true;
        }
    }

    // no cycle, if it exits while loop
    return false;
}

/*
 * Problem: Merge Two Sorted Lists
 *
 * Description:
 * You are given the heads of two sorted linked lists, list1 and list2. Your task is to merge these two
 * lists into one single sorted list. The merged list should be constructed by splicing together the nodes
 * of the first two lists without creating new nodes, but by rearranging the nodes from the given lists.
 *
 * Task:
 * Implement a function that merges two sorted linked lists and returns the head of the newly merged sorted
 * linked list.
 *
 * Prototype:
 * struct Node* mergeTwoLists(struct Node* list1, struct Node* list2);
 *
 * Note:
 * Both list1 and list2 are sorted in non-decreasing order.
 */

static struct Node* mergeLists(struct Node* list1, struct Node* list2)
{
	//base cases, if one of the lists is NULL, return the other
	if (list1 == NULL){
		return list2;
	}
	if (list2 == NULL){
		return list1;
	}

	if(list1->data <= list2->data){ //if data from list1 node is less than or equal to list2 node
		list1->next = mergeLists(list1->next, list2); //move to next node in list1
													//list1 is chosen as current node to be added to merged list
													//recursive call returns the rest of merged list.
													//list1->next keeps the list linked, if it was just list1, it would break merged list
		return list1; //return node from list1 to be added to merged list
	}
	else {
		list2->next = mergeLists(list1, list2->next); //move to next node in list2
		return list2; //return node from list2
	}
}

#endif
