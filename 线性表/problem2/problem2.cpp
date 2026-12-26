#include <iostream>
using namespace std;

class List;
class ListNode
{
	friend class List;

public:
	ListNode(int value = 0)
		:data(value), link(0)
	{
	}

private:
	int data;
	ListNode* link;
};

class List
{
public:
	List(int n)
		: last(0)
	{
		for (int i = 1;i <= n;i++)
		{
			ListNode* temp = new ListNode(i);
			if (last == 0)
			{
				last = temp;
				temp->link = temp;
			}
			else
			{
				temp->link = last->link;
				last->link = temp;
				last = temp;
			}
		}
	}

	~List()
	{
		while (last)
		{
			DeleteNext(last);
		}
	}

	void DeleteNext(ListNode* ptr)
	{
		if (last == last->link)
		{
			delete last;
			last = 0;
			return;
		}
		else if (ptr->link == last)
		{
			last = ptr;
		}

		ListNode* temp = ptr->link->link;
		delete ptr->link;
		ptr->link = temp;
	}

	void Joseph(int n, int m)
	{
		if (last == 0)
		{
			return;
		}

		int count = 0;
		ListNode* prev = this->last;

		while (last->link != last)
		{
			if (count == (m - 1) % n)
			{
				cout << prev->link->data << ',';
				DeleteNext(prev);
				count = 0;
				n--;
			}
			else
			{
				count++;
				prev = prev->link;
			}
		}
		cout << last->data;
		DeleteNext(last);
	}
private:
	ListNode* last;
};

int main()
{
	int n, m;

	for (int i = 0;i < 3;i++)
	{
		cout << "n,m" << endl;
		cin >> n >> m;
		List A(n);
		A.Joseph(n, m);
		cout << endl;
	}
}