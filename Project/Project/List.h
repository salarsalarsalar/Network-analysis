#pragma once
//19i-0600_19i-1716
//Atif Munir and Salar Ahmed
//Data structure Project
//Graphs Implementation


template <typename T>
struct Node
{
	T data;						// stores data
	Node<T>* next;				// stores address of next node

};


template <typename T>
class List
{
private:

	

	Node<T>* head;
	Node<T>* tail;		
	int size;			

public:
	List()
	{
		head = tail = nullptr;
		size = 0;
	}

	int getSize() const
	{
		return size;
	}

	// adds at the end
	void addNode(T nodeData)
	{

		if (head == nullptr)
		{
			head = new Node<T>;
			head->data = nodeData;
			head->next = nullptr;

			tail = head;
		}
		else
		{
			tail->next = new Node<T>;
			tail->next->data = nodeData;
			tail->next->next = nullptr;
			tail = tail->next;
		}
		size++;
	}

	// TODO add invalid index
	T& get(int index) {
		int i = -1;
		Node<T>* current = head;
		while (current != nullptr) {
			i++;
			if (i == index)
				return current->data;
			current = current->next;
		}
	}



	// deletes node at given index
	void deleteNode(int index)
	{
		Node<T>* previous = nullptr;
		Node<T>* current = head;

		int indexCount = 0;

		while (current != nullptr && indexCount != index)
		{
			previous = current;
			current = current->next;
			indexCount++;
		}

		if (current != nullptr)
		{
			if (previous != nullptr)
			{
				previous->next = current->next;
				delete current;
			}
			else
			{
				head = current->next;
				delete current;
			}
			size--;
		}

	}

	void makeNull()
	{
		while (head != nullptr)
			deleteNode(0);
		head = nullptr;
		tail = nullptr;
		size = 0;

	}

	bool exists(T obj)
	{
		Node<T>* current = head;
		while (current != nullptr)
		{
			if (current->data == obj)
				return true;
			current = current->next;
		}
		return false;
	}


	/*
	List(const List<T>& obj ) {
		this->makeNull();
		Node<T>* current = obj.head;

		while (current != nullptr)
		{
			addNode(current->data);
			current = current->next;
		}

	}
	*/

	~List()
	{
		makeNull();
	}





	/*

	T& lastNode()
	{
		Node<T>* current = head;
		Node<T>* returnNode = nullptr ;
		while (current != nullptr)
		{
			returnNode = current;
			current = current->next;
		}

		if (returnNode)
			return returnNode->data;
	}

	Node<T>*& first()
	{
		return head;
	}

	Node<T>*& last()
	{
		Node<T>* current = head;
		Node<T>* returnNode = nullptr;
		while (current != nullptr)
		{
			returnNode = current;
			current = current->next;
		}



	}


	
	
	List<T>& operator= (List<T>& obj)
	{
		this->makeNull();
		Node<T>* current = obj.head;

		while (current != nullptr)
		{
			addNode(current->data);
			current = current->next;
		}

		return *this;
	}
	
	
	T& operator[](int index)
	{
		Node<T>* current = head;
		int nodeIndex = 0;
		while (current != nullptr)
		{
			if (nodeIndex == index)
				return current->data;
			current = current->next;
			nodeIndex++;
		}

		//		throw () // add throw command
		//		{

		//		}
	}

	*/






};

