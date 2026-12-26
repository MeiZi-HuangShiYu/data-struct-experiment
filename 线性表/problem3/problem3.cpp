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

    List()
        :first(0)
    {
    }

    void InsertTail(int value)
    {
        ListNode* temp = new ListNode(value);
        if (first == 0)
        {
            first = temp;
        }
        else
        {
            ListNode* p = first;
            while (p->link != 0)
                p = p->link;
            p->link = temp;
        }
    }

    bool Is()
    {
        if (first == 0 || first->link == 0)
            return true;

        ListNode* p = 0;
        ListNode* q = first;
        ListNode* r = first->link;
        ListNode* fast = first;
        while (fast->link != 0 && fast->link->link != 0)
        {
            fast = fast->link->link;
            if (q == first)
            {
                first->link = 0;
            }

            p = q;
            q = r;
            r = r->link;
            q->link = p;
        }

        if (fast->link)
        {
            while (r && q)
            {
                if (r->data != q->data)
                {
                    return false;
                }
                r = r->link;
                q = q->link;
            }
        }
        else
        {
            while (r && p)
            {
                if (r->data != p->data)
                {
                    return false;
                }
                r = r->link;
                p = p->link;
            }
        }
        return true;
    }

private:
    ListNode* first;
};

int main()
{
    int n;
    for (int i = 0;i < 3;i++)
    {
        List L;
        cin >> n;
        for (int i = 0;i < n;i++)
        {
            int num = 0;
            cin >> num;
            L.InsertTail(num);
        }
        cout << (L.Is() ? "Yes" : "No") << endl;
    }
}