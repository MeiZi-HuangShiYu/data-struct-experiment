#include <iostream>
using namespace std;

const int len = 10;
int arr[len] = { 26,5,37,1,61,11,59,15,48,19 };

void print(int arr[],int left,int right) 
{
	cout << "[";

	for (int i = left;i < right;i++)
	{
		cout << " " << arr[i];
	}

	cout << "]";
}

void quickSort(int arr[],int left,int right)
{
	if (left >= right-1)
	{
		return;
	}

	cout << "划分：";
	print(arr, left, right);

	int mid = (left + right - 1) / 2;
	int pivot = arr[mid];
	arr[mid] = arr[left];

	cout << "  基准：" << pivot;

	int i = left + 1;
	int j = right - 1;

	while (i <= j)
	{
		while (i <= j && arr[i] <= pivot)
		{
			i++;
		}

		while (j >= i && arr[j] >= pivot)
		{
			j--;
		}

		if (i < j)
		{
			int temp = arr[i];
			arr[i] = arr[j];
			arr[j] = temp;
		}
	}

	arr[left] = arr[j];
	arr[j] = pivot;

	cout << "  结果：";
	print(arr, 0, len);
	cout << endl;

	quickSort(arr, left, j);
	quickSort(arr, j+1, right);
}

int main()
{
	cout << "初始：";
	print(arr, 0, len);
	cout << endl;

	quickSort(arr, 0, len);

	cout << "结束：";
	print(arr, 0, len);
	cout << endl;
}