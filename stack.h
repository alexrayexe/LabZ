#pragma once
#include <iostream>
#include "bus.h"
#include "trolley.h"
#include "dump.h"

template <typename T>
class Stack
{
	struct Node
	{
		T data;
		Node* next;
		Node(const T& d, Node* n = nullptr) : data(d), next(n) {}
	};
	Node* top = nullptr;
	int size = 0;

	void copy_stack(Node* cur_node)
	{
		if (cur_node == nullptr)
			return;
		copy_stack(cur_node->next);
		push(cur_node->data);
	}
	void show_stack(Node* node, std::ostream& os) const
	{
		if (node->next != nullptr)
			show_stack(node->next, os);
		os << node->data << std::endl;
	}
public:
	Stack() {}
	~Stack()
	{
		delete_stack();
	}
	Stack(const Stack& other)
	{
		if (other.size > 0)
		{
			copy_stack(other.top);
		}
	}
	int get_size() const { return size; }
	Stack& operator = (const Stack& right)
	{
		if (&right != this)
		{
			delete_stack();
			copy_stack(right.top);
		}
		return *this;
	}
	void push(const T& value)
	{
		Node* new_node = new Node(value);
		new_node->next = top;
		top = new_node;
		size++;
	}
	T pop()
	{
		if (top == nullptr)
		{
			std::cout << "Стек пуст!" << std::endl;
			return T();
		}
		T temp_data = top->data;
		Node* temp_node = top;
		top = top->next;
		delete temp_node;
		size--;

		return temp_data;
	}
	T pop(int num)
	{
		if (num < 1 || num > size)
		{
			std::cout << "Неверный номер!" << std::endl;
			return T();
		}
		if (num == size)
			return pop();
		Node* cur_node = top;
		for (int i = size; i > num + 1; i--)
			cur_node = cur_node->next;

		Node* del_node = cur_node->next;
		cur_node->next = del_node->next;
		T ret = del_node->data;
		delete del_node;
		size--;
		return ret;
	}
	friend std::ostream& operator <<(std::ostream& os, const Stack& st)
	{
		if (st.top == nullptr)
		{
			os << "Стек пуст!" << std::endl;
			return os;
		}
		st.top->data.print_table();
		st.show_stack(st.top, os);
		return os;
	}

	void delete_stack()
	{
		while (top)
			pop();
		size = 0;
	}
	T* find(int num)
	{
		if (num < 1 || num > size)
		{
			std::cout << "Неверный номер!" << std::endl;
			return nullptr;
		}
		Node* cur_node = top;
		for (int i = size; i > num; i--)
			cur_node = cur_node->next;
		return &(cur_node->data);
	}
};
