
template<class ItemType>
Node<ItemType>* LinkedList<ItemType>::getNodeAt(int position) const{
	// enforce precondition
	if((position >= 1) && (position <= itemCount)){
		// Count from the beginning of the chain
		Node<ItemType>* curPtr = headPtr;
		for (int skip = 1; skip < position; skip++){
			curPtr = curPtr->getNext();
		}
		return curPtr;
	}
	return nullptr;
} 

template<class ItemType>
LinkedList<ItemType>::LinkedList() : headPtr(nullptr), itemCount(0){}

template<class ItemType>
LinkedList<ItemType>::LinkedList(const LinkedList<ItemType>& aList){


// If the original list is empty
    if (aList.headPtr == nullptr) {
        headPtr = nullptr; 
        return;
    }

	//store the count
	itemCount = aList.itemCount;

	// Create the head node
    headPtr = new Node<ItemType>(aList.headPtr->getItem());
    Node<ItemType>* current = aList.headPtr->getNext(); // Pointer for the source list
    
	//Ptr for destination
	Node<ItemType>* DestPtr = headPtr; 
	
	
    // Loop through the source list and copy nodes
    while (current != nullptr) {
        
		Node<ItemType>* NewElement = new Node<ItemType>(current->getItem());
        
		DestPtr->setNext(NewElement); 
		
		  DestPtr = NewElement;
		
		current = current->getNext(); 
    }

// Set the next of the last node to nullptr
    DestPtr->setNext(nullptr); 

}

template<class ItemType>
bool LinkedList<ItemType>::isEmpty() const{
	return itemCount == 0;
}

template<class ItemType>
int LinkedList<ItemType>::getLength() const{
	return itemCount;
}

template<class ItemType>
bool LinkedList<ItemType>::insert(int newPosition, const ItemType& newEntry){

	bool ableToInsert =  (newPosition >= 1 && newPosition <= itemCount + 1);
	
	if(ableToInsert)
	{
		//create a new Node For the new Entry
		Node<ItemType>* newEntryNode = new Node<ItemType>(newEntry);
		Node<ItemType>* current; 		

	//front
	if(newPosition ==1)
	{	
		 newEntryNode->setNext(headPtr);

		headPtr = newEntryNode;
	}
	//if at the end
	else if(newPosition == getLength()+ 1)
	{
		//get the Node Right at the ending
		current = getNodeAt(itemCount);

		//set the current next node to be the new Entry
		current->setNext(newEntryNode);

		//set the next pointer to be null
		newEntryNode->setNext(nullptr);

	}

	//if in the middle
	else
	{
			//get the node right before the position
			 Node<ItemType>* previous = getNodeAt(newPosition - 1);
			 
			 //set the new node to the next node of previous
			 //ie newEntry->Previous+1
			 newEntryNode->setNext(previous->getNext()); 

			 //set the previous node to the next entry node
			 //ie Previous->newEntry
			 previous->setNext(newEntryNode); 


	}

		itemCount++;
	}
	

	return ableToInsert;
}

template<class ItemType>
bool LinkedList<ItemType>::remove(int position){
	bool ableToRemove = (position >= 1) && (position <= itemCount);
	if (ableToRemove)
	{
		Node<ItemType>* ptrToDelete = nullptr;

		
		if (position == 1){
			// Remove the first node in the chain
			ptrToDelete = headPtr; // Save pointer to node 
			headPtr = headPtr->getNext();// save pointer to next node
		
		}
		else{
			// Find node that is before the one to remove
			Node<ItemType>* prevPtr = getNodeAt(position - 1);
			// Point to node to remove
			ptrToDelete = prevPtr->getNext();
			// Disconnect indicated node from chain by connecting the prior node with the one after
			prevPtr->setNext(ptrToDelete->getNext());
		}

		ptrToDelete->setNext(nullptr);
		
		delete ptrToDelete;
		
		ptrToDelete = nullptr;
		
		itemCount--; // Decrease count of entries
	}
	return ableToRemove;
}

template<class ItemType>
void LinkedList<ItemType>::clear(){

//create pointers to the current pointer and the next one
Node <ItemType> *current = headPtr;
Node <ItemType> *next; 

	//go through the linked list using a while loop and check if the current pointer is not null
	while(current != nullptr)
	{
		//get the current next element and store it in the next pointer
		next = current->getNext();

		//delete the current element
		 delete current;

		//set the current element to the next one
		 current = next;
	
	}

	//set the head pointer to null
	headPtr = nullptr;

	//set the item count to zero
	itemCount = 0;

}

template<class ItemType>
ItemType LinkedList<ItemType>::getEntry(int position) const {
   
    ItemType temp;

	Node<ItemType> *localNode = getNodeAt(position);
 		//call the getNodeAt function with the certian position 
	temp  = localNode->getItem();

    return temp;
} 

template<class ItemType>
ItemType LinkedList<ItemType>::replace(int position, const ItemType& newEntry){
	// enforce precondition
	bool ableToReplace = (position >= 1) && (position <= itemCount);
	if (ableToReplace){
		Node<ItemType>* nodePtr = getNodeAt(position);
		ItemType oldEntry = nodePtr->getItem();
		nodePtr->setItem(newEntry);	
		return oldEntry;	
	} 
	throw "Item not found";
}

template<class ItemType>
LinkedList<ItemType>::~LinkedList(){
	clear();
} 
