#pragma once
//19i-0600_19i-1716
//Atif Munir and Salar Ahmed
//Data structure Project
//Graphs Implementation
#include <iostream>

template <typename T>
struct QueueNode
{
	T value;
	QueueNode* next;
};

template <typename T>
class Queue
{
	QueueNode<T>* front;
	QueueNode<T>* rear;
	int count;

public:
	
	Queue()
	{
		front = rear = NULL;
		count = 0;
	}

	void enqueue(T _value)
	{
		QueueNode<T>* newNode = new QueueNode<T>;
		newNode->value = _value;
		newNode->next = NULL;

		if (isEmpty())
			front = rear = newNode;
		else
		{
			rear->next = newNode;
			rear = newNode;
		}
		count++;
	}
/*
	T dequeue()
	{
		QueueNode<T>* tempNode;
		T returnValue;

		if (isEmpty())
			std::cout << "The Queue is Empty.\n";
		else
		{
			returnValue = front->value;
			tempNode = front->next;
			delete front;
			front = tempNode;
			count--;
		}
		return returnValue;
	}
*/
	void dequeue(T& _value)
	{
		QueueNode<T>* tempNode;

		if (isEmpty())
			std::cout << "The Queue is Empty.\n";
		else
		{
			_value = front->value;
			tempNode = front->next;
			delete front;
			front = tempNode;
			count--;
		}
		//return returnValue;
	}



	bool isEmpty()
	{
		if (count == 0)
			return true;
		return false;
	}

	void makeNull()
	{
		T dummy;
		if (!isEmpty())
			dequeue(dummy);
	}

	~Queue()
	{
		makeNull();
	}
};

