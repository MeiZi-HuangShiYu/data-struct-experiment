#include <iostream>
#include <stack>
#include <queue>
using namespace std;

const int N = 5;

class Graph;
class ListNode
{
    friend class Graph;

public:
    ListNode(int t = 0, int we = 0)
        :data(t), w(we), next(0)
    {}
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
        ListNode* ptr1 = new ListNode(e2, w);
        ptr1->next = HeadNodes[e1];
        HeadNodes[e1] = ptr1;

        ListNode* ptr2 = new ListNode(e1, w);
        ptr2->next = HeadNodes[e2];
        HeadNodes[e2] = ptr2;
    }

    void DFS(int u) 
    {
        stack<int> s;
        bool visited[N] = { 0 };

        cout << "DFS: ";
        s.push(u);

        
        while (!s.empty())
        {
            int now = s.top();
            s.pop();
            if (visited[now]) continue;

            cout << now << " ";
            visited[now] = 1;

            int nb[N];
            int cnt = 0;
            getSortedNeighbors(now, nb, cnt);

            for (int i = cnt - 1;i >= 0;i--)
            {
                int v = nb[i];
                if (!visited[v])
                {
                    s.push(v);
                }
            }
        }
        cout << endl;
    }

    void BFS(int u)
    {
        queue<int> q;
        bool visited[N] = { 0 };

        cout << "BFS: ";
        visited[u] = 1;
        q.push(u);
        
        while (!q.empty())
        {
            int now = q.front();
            q.pop();
            cout << now << " ";

            int nb[N];
            int cnt = 0;
            getSortedNeighbors(now, nb, cnt);

            for (int i = 0;i < cnt;i++)
            {
                int v = nb[i];
                if (visited[v] == 0)
                {
                    visited[v] = 1;
                    q.push(v);
                }
            }
        }
        cout << endl;
    }

    void havepath(int from, int to)
    {
        queue<int> q;
        bool visited[N] = { 0 };

        visited[from] = 1;
        q.push(from);

        while (!q.empty())
        {
            int now = q.front();
            q.pop();
            if (now == to)
            {
                cout << "from " << from << " to " << to << " have path!" << endl;
                return;
            }

            int nb[N];
            int cnt = 0;
            getSortedNeighbors(now, nb, cnt);

            for (int i = 0;i < cnt;i++)
            {
                int v = nb[i];
                if (visited[v] == 0)
                {
                    visited[v] = 1;
                    q.push(v);
                }
            }
        }
        cout << "from " << from << " to " << to << " no path!" << endl;
    }
private:
    void getSortedNeighbors(int u, int nb[N], int& cnt) const
    {
        cnt = 0;
        ListNode* p = HeadNodes[u];
        while (p != 0)
        {
            nb[cnt++] = p->data;
            p = p->next;
        }

        for (int i = 0; i < cnt - 1; i++)
        {
            for (int j = i + 1; j < cnt; j++)
            {
                if (nb[j] < nb[i])
                {
                    int tmp = nb[i];
                    nb[i] = nb[j];
                    nb[j] = tmp;
                }
            }
        }
    }

    ListNode* HeadNodes[N];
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

    g.DFS(4);
    g.BFS(4);
    g.havepath(3, 1);
}
