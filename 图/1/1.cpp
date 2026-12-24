#include <iostream>
using namespace std;

const int N = 5;

class Graph;
class ListNode
{
    friend class Graph;

public:
    ListNode(int t = 0, int we = 0)
        :data(t), w(we), next(0)
    {
    }

    void print()
    {
        cout << "<" << data << "," << w << ">";
    }
private:
    int data;
    int w;
    ListNode* next;
};

class Graph
{
public:
    Graph()
    {
        for (int i = 0;i < N;i++)
        {
            HeadNodes[i] = 0;
            for (int j = 0;j < N;j++)
            {
                G[i][j] = 0;
            }
        }
    }

    ~Graph()
    {
        for (int i = 0; i < N; i++)
        {
            ListNode* p = HeadNodes[i];
            while (p != 0)
            {
                ListNode* q = p->next;
                delete p;
                p = q;
            }
        }
    }

    void insert(int e1, int e2, int w)
    {
        G[e1][e2] = w;
        G[e2][e1] = w;

        ListNode* ptr1 = new ListNode(e2, w);
        ptr1->next = HeadNodes[e1];
        HeadNodes[e1] = ptr1;

        ListNode* ptr2 = new ListNode(e1, w);
        ptr2->next = HeadNodes[e2];
        HeadNodes[e2] = ptr2;

    }

    void printG() const
    {
        cout << "邻接矩阵(0代表无路径):" << endl;
        for (int i = 0;i < N;i++)
        {
            for (int j = 0;j < N;j++)
            {
                cout << G[i][j] << " ";
            }
            cout << endl;
        }
    }

    void printL() const
    {
        cout << "邻接表<data,weight>:" << endl;
        for (int i = 0;i < N;i++)
        {
            cout << "["<<i<<"]--> ";
            ListNode* now = HeadNodes[i];
            while (now != 0)
            {
                now->print();
                now = now->next;
                cout << " --> ";
            }
            cout << "0" << endl;
        }
    }

    int degree(int u)
    {
        int count = 0;
        ListNode* now = HeadNodes[u];
        while (now != 0)
        {
            now = now->next;
            count++;
        }

        return count;
    }
private:
    ListNode* HeadNodes[N];
    int G[N][N];
};

int main()
{
    Graph g;
    g.insert(0, 1, 1);
    g.insert(0, 2, 3);
    g.insert(0, 3, 4);
    g.insert(0, 4, 7);
    g.insert(1, 2, 2);
    g.insert(2, 3, 5);
    g.insert(2, 4, 8);
    g.insert(3, 4, 6);

    g.printG();
    g.printL();

    cout << "节点 2 的度为 " << g.degree(2) << endl;
}
