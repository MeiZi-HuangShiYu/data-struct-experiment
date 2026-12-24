#include <iostream>
using namespace std;

class MinHeap
{
public:
	MinHeap()
		:size(0)
	{
		for (int i = 0;i < MaxSize;i++)
		{
			heap[i] = 0;
		}
	}

	void Insert(int value)
	{
		if (size >= MaxSize)
		{
			cout << "堆已满" << endl;
			return;
		}

		size++;
		int now = size;

		for (;now > 1;)
		{
			if (value >= heap[now / 2]) break;
			heap[now] = heap[now / 2];
			now /= 2;
		}
		heap[now] = value;
		return;
	}

	int DeleteMin()
	{
		if (size == 0)
		{
			cout << "空堆无法删除" << endl;
			return -1;
		}

		int minvalue = heap[1];
		int k = heap[size];
		size--;

		int now = 1;
		int next = 2;
		for (;next <= size;)
		{
			if (next<size && heap[next] > heap[next + 1])
			{
				next++;
			}

			if (k < heap[next]) break;

			heap[now] = heap[next];
			now = next;
			next *= 2;
		}
		heap[now] = k;
		return minvalue;
	}

	void Print() const
	{
		if (size == 0)
		{
			cout << "堆空" << endl;
		}
		else
		{
			cout << '(';
			for (int i = 1;i <size;i++)
			{
				cout << heap[i] << ", ";
			}

			cout << heap[size] << ')' << endl;
		}
	}
private:
	const int MaxSize = 99;
	int heap[100];
	int size;
};

int main()
{
	int arr[8] = { 8,2,9,3,6,7,1,5 };
	MinHeap heap;

	cout << "创建空堆" << endl;
	heap.Print();

	for (int i = 0;i < 8;i++)
	{
		heap.Insert(arr[i]);
	}
	cout << "依次插入8个数" << endl;
	heap.Print();
	for (int i = 0;i < 8;i++)
	{
		cout << "删除最小数:" << heap.DeleteMin() << endl;
		heap.Print();
	}
}