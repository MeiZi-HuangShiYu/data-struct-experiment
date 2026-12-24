#include <iostream>
using namespace std;

const int N = 5;

class Graph;
class MinHeap;

class ListNode
{
    friend class Graph;

public:
    ListNode(int t = 0, int we = 0)
        : data(t), w(we), next(0)
    {
    }

private:
    int data;
    int w;
    ListNode* next;
};

class Edge
{
    friend class Graph;
    friend class MinHeap;

public:
    Edge(int u, int v, int l)
        : v1(u), v2(v), w(l)
    {
    }

    bool operator>(const Edge& other) const
    {
        return w > other.w;
    }

private:
    int v1;
    int v2;
    int w;
};

class MinHeap
{
public:
    MinHeap()
        : size(0)
    {
    }

    ~MinHeap()
    {
        while (!empty())
            delete DeleteMin();
    }

    bool empty() const
    {
        return size == 0;
    }

    void Insert(Edge* e)
    {
        if (size >= MaxSize)
        {
            cout << "堆已满" << endl;
            return;
        }

        size++;
        int now = size;

        while (now > 1)
        {
            if (*e > *heap[now / 2])
                break;
            heap[now] = heap[now / 2];
            now /= 2;
        }

        heap[now] = e;
    }

    Edge* DeleteMin()
    {
        if (empty())
        {
            cout << "空堆无法删除" << endl;
            return 0;
        }

        Edge* mine = heap[1];
        Edge* k = heap[size];
        size--;

        int now = 1;
        int next = 2;

        while (next <= size)
        {
            if (next < size && *heap[next] > *heap[next + 1])
                next++;

            if (*heap[next] > *k)
                break;

            heap[now] = heap[next];
            now = next;
            next *= 2;
        }

        heap[now] = k;
        return mine;
    }

private:
    static const int MaxSize = 100;
    Edge* heap[MaxSize + 1];
    int size;
};

class Graph
{
public:
    Graph()
    {
        for (int i = 0; i < N; i++)
        {
            HeadNodes[i] = 0;
            fa[i] = i;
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

    void createheap()
    {
        for (int i = 0; i < N; i++)
        {
            ListNode* ptr = HeadNodes[i];
            while (ptr != 0)
            {
                // 每条无向边只加一次
                if (i < ptr->data)
                {
                    Edge* e = new Edge(i, ptr->data, ptr->w);
                    eset.Insert(e);
                }
                ptr = ptr->next;
            }
        }
    }

    int find(int x)
    {
        if (fa[x] != x)
            fa[x] = find(fa[x]);
        return fa[x];
    }

    void kruscal()
    {
        createheap();

        int edgenum = 0;
        int sum = 0;

        for (int i = 0; i < N; i++)
            fa[i] = i;

        cout << "Kruscal: " << endl;

        while (edgenum < N - 1 && !eset.empty())
        {
            Edge* mine = eset.DeleteMin();

            int r1 = find(mine->v1);
            int r2 = find(mine->v2);

            if (r1 != r2)
            {
                cout << "( " << mine->v1 << " , " << mine->v2 << " ) "
                    << "权: " << mine->w << endl;
                fa[r1] = r2;
                sum += mine->w;
                edgenum++;
            }

            delete mine;
        }

        if (edgenum < N - 1)
        {
            cout << "无最小生成树" << endl;
            return;
        }

        cout << "总权值: " << sum << endl;
    }

private:
    ListNode* HeadNodes[N];
    MinHeap eset;
    int fa[N];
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

    g.kruscal();

    return 0;
}