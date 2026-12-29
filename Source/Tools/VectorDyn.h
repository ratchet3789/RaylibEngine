//
// Created by addic on 2026/12/10.
//

#ifndef SHOOTER_RAYLIB_VECTORDYN_H
#define SHOOTER_RAYLIB_VECTORDYN_H
#include <stdexcept>

/*
 * Packed Array
 * Swap and Pop
 * Back Index
 */

template<typename T>
class ArrayDyn
{
public:
	ArrayDyn() : size(0), capacity(1) { array = new T[capacity]; }
	~ArrayDyn() { delete[] array; }

	// Copy
	ArrayDyn(const ArrayDyn &Other) : size(Other.size), capacity(Other.capacity)
	{
		array = new T[capacity];
		for (size_t i = 0; i < size; i++)
		{
			array[i] = Other.array[i];
		}
	}

	ArrayDyn &operator=(const ArrayDyn &Other)
	{
		if (this == &Other) return *this;

		delete[] array;
		size = Other.size;
		capacity = Other.capacity;
		array = new T[capacity];
		for (size_t i = 0; i < size; i++)
		{
			array[i] = Other.array[i];
		}
		return *this;
	}

	// Move
	ArrayDyn(ArrayDyn &&Other) noexcept : array(Other.array), size(Other.size), capacity(Other.capacity)
	{
		Other.array = nullptr;
		Other.size = 0;
		Other.capacity = 0;
	}

	ArrayDyn &operator=(ArrayDyn &&Other) noexcept
	{
		if (this == &Other) return *this;

		delete[] array;

		array = Other.array;
		size = Other.size;
		capacity = Other.capacity;

		Other.array = nullptr;
		Other.size = 0;
		Other.capacity = 0;

		return *this;
	}

	void Resize()
	{
		capacity *= 2;
		T *NewArray = new T[capacity];
		for (size_t i = 0; i < size; i++)
		{
			NewArray[i] = array[i];
		}
		delete[] array;
		array = NewArray;
	}

	void Reserve(size_t reservedSize)
	{
		capacity = size = reservedSize;
		T *NewArray = new T[capacity];
		for (size_t i = 0; i < size; i++)
		{
			NewArray[i] = T();
		}
		delete[] array;
		array = NewArray;
	}

	void RemoveFromTail(const T &Element)
	{
		if (size > 0)
			size--;
	}

	void AddToTail(const T &Element)
	{
		if (size == capacity)
			Resize();
		array[size] = Element;
		size++;
	}

	T& operator[](size_t index)
	{
		if (index >= size)
			throw std::out_of_range("Index out of bounds!");
		return array[index];
	}

	void Swap(size_t a, size_t b)
	{
		if (a >= size || b >= size)
			throw std::out_of_range("Index out of bounds!");

		if (a == b)
			throw std::logic_error("Cannot swap identical values!");

		T* temp = array[a];
		array[a] = array[b];
	}

	void SwapPop(size_t index)
	{
		if (index >= size)
			throw std::out_of_range("Index out of bounds!");

		delete array[index];
		size--;

		if (index != size)
		{
			array[index] = array[size];
		}

		array[size] = nullptr;
	}

	// Gets the active elements
	size_t Count() const { return size; }
	// Gets the full length
	size_t Capacity() const { return capacity; }

private:
	T* array;
	size_t size;
	size_t capacity;
};

#endif //SHOOTER_RAYLIB_VECTORDYN_H
