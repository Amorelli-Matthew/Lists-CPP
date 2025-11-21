template<class ItemType>
ArrayList<ItemType>::ArrayList() : maxCount(DEFAULT_CAPACITY), itemCount(0){}

template<class ItemType>
ArrayList<ItemType>::ArrayList(const ArrayList<ItemType>& aList){

	maxCount = aList.maxCount;

	itemCount = aList.itemCount;

	//set the items array to the max number of items
	items[maxCount];

	for(int i = 0; i <= itemCount; i++)
	{
		items[i] = aList.items[i];
	}

}

template<class ItemType>
bool ArrayList<ItemType>::isEmpty() const{

	return itemCount == 0;
}

template<class ItemType>
int ArrayList<ItemType>::getLength() const{
	return itemCount;
}

template<class ItemType>
bool ArrayList<ItemType>::insert(int newPosition, const ItemType& newEntry){
	bool ableToInsert = (newPosition >= 1) &&
                            (newPosition <= itemCount + 1) &&
                            (itemCount < maxCount);
	if (ableToInsert){
		for(int pos = itemCount + 1; pos > newPosition; pos--){
			items[pos] = items[pos - 1];
        	}
        	items[newPosition] = newEntry;
        	itemCount++;
    	}
    	return ableToInsert;
}

template<class ItemType>
bool ArrayList<ItemType>::remove(int position){

		//shift everything to the left..not the right...
        for (int i = position ; i <= itemCount - 1; i++)
		{
          	  items[i] = items[i + 1];
 	   }

		//decrease the item count
		itemCount--;

    	return false;
}

template<class ItemType>
void ArrayList<ItemType>::clear(){
	itemCount = 0;
}

template<class ItemType>
ItemType ArrayList<ItemType>::getEntry(int position) const {
	bool ableToGet = (position >= 1) && (position <= itemCount);

	if (ableToGet){
		return items[position];
	} 
	throw "Item not found";
} 

template<class ItemType>
ItemType ArrayList<ItemType>::replace(int position, const ItemType& newEntry){

		bool isThere = (position >= 0) && (position <= itemCount); 

			ItemType temp;

			if(isThere)
			{
				//grab and replace the item
				
			 temp = items[position];
				
			items[position] = newEntry;

			}

		
    
    	return temp;
}
