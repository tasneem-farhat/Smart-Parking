#pragma once
#pragma once

#include <iostream>
using namespace std;

template<typename ItemType>
class Node {
public:
	ItemType data; // data
	Node* next; // pointer to next
};

template<typename ItemType>
class List {

	Node<ItemType>* head;

public:

	// Class constructor. Note that We don't need the Parameterized constructor with the max here.
	List(void);

	// Destructor
	~List(void);

	// Function: Determines whether the list is empty.
	// Pre:  List has been initialized.
	// Post: Function value = (list is empty)
	bool IsEmpty();

	// Function: Adds newItem to the list at a specific place and returns the created node.
	// Pre:  List has been initialized.
	// Post: New item is added and the created node are returned.
	Node<ItemType>* AddSpot(int index, ItemType x);

	// Function: Searches the list for a specific value.
	// Pre:  List has been initialized.
	// Post: Location of the value is returned if found otherwise 0 is returned
	int FindSpot(ItemType x);

	// Function: Deletes a node by its value
	// Pre:  List has been initialized.
	// Post: Node is deleted from the list.
	int DeleteSpot(ItemType x);

	void DisplayAllSpots(void);
	void DisplayAvailableSpots(void);
	
};

template<typename ItemType>
List<ItemType>::List(void)
{
	head = NULL;
}

template<typename ItemType>
List<ItemType>::~List(void)
{
	Node<ItemType>* currNode = head;
	Node<ItemType>* nextNode = NULL;
	while (currNode != NULL) {
		nextNode = currNode->next;
		delete currNode; // destroy the current node
		currNode = nextNode;
	}
}

template<typename ItemType>
bool List<ItemType>::IsEmpty()
{
	return head == NULL;
}


template <typename ItemType>
Node<ItemType>* List<ItemType>::AddSpot(ItemType x)
{

	Node<ItemType>* currNode = head;

	while (currNode && index > currIndex) {
		currNode = currNode->next;
		currIndex++;
	}
	if (index > 0 && currNode == NULL)return NULL;//wrong index(input)

	Node<ItemType>* newNode = new Node<ItemType>;
	newNode->data = x;
	if (index == 0) //insert in head
	{
		newNode->next = head;//old head
		head = newNode;
	}
	else
	{
		newNode->next = currNode->next;
		currNode->next = newNode;
	}

	return newNode;
}


template<typename ItemType>
int List<ItemType>::FindSpot(ItemType x)
{
	Node<ItemType>* currNode = head;
	int currIndex = 1;
	while (currNode && currNode->data != x) {
		currNode = currNode->next;
		currIndex++;
	}
	if (currNode)
		return currIndex;//find success
	return 0;//find fail
}

template<typename ItemType>
int List<ItemType>::DeleteSpot(ItemType x)
{
	Node<ItemType>* prevNode = NULL;
	Node<ItemType>* currNode = head;
	int currIndex = 1;
	while (currNode && currNode->data != x) { //=find + prev=curr
		prevNode = currNode;
		currNode = currNode->next;
		currIndex++;
	}
	if (currNode) {
		if (prevNode)//remove from middel
		{
			prevNode->next = currNode->next;
			delete currNode;
		}
		else//REMOVE from first(prev=null)
		{
			head = currNode->next;
			delete currNode;
		}
		return currIndex;
	}
	return 0;
}

template<typename ItemType>
void List<ItemType>::DisplayAllSpots(void) {
	
	Node<ItemType>* currNode = head;
	while (currNode != NULL) {
		cout << currNode->data << endl;
		currNode = currNode->next;
	
	}
	
}

template<typename ItemType>
void List<ItemType>::DisplayAvailableSpots(void) {
	
	Node<ItemType>* currNode = head;
	while (cur != NULL) {
		if (currNode->data.IsAvailability()) {
			cout << currNode->data.spotId;
		}
		currNode = currNode->next;
	}

}







