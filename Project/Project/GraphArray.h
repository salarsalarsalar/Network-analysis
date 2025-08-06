#pragma once
//19i-0600_19i-1716
//Atif Munir and Salar Ahmed
//Data structure Project
//Graphs Implementation

template <typename T>
class GraphArray {

	T* array;
	int size;
public:
	GraphArray() {
		size = 26200;
		array = new T [size];
		for (int i = 0; i < size; ++i)
			array[i] = nullptr;
	}


	GraphArray(int _size) {
		size = _size;
		array = new T [size];
		for (int i = 0; i < size; ++i)
			array[i] = nullptr;
	}

	int getSize() {
		return size;
	}

	T& get(int index) {

		return array[index];
	}

	void add(int index, T data) {
		array[index] = data;
	}

	~GraphArray() {
		delete[]array;
	}

};