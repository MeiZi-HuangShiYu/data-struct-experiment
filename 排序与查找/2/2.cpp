#include <iostream>
#include <vector>
using namespace std;

class HuffmanTree;
class MinHeap;

class TreeNode {
    friend class HuffmanTree;
    friend class MinHeap;
public:
    TreeNode(int value) : data(value), leftChild(nullptr), rightChild(nullptr) {}
private:
    int data;
    TreeNode* leftChild;
    TreeNode* rightChild;
};

class MinHeap
{
    friend class HuffmanTree;
public:
    MinHeap()
        :size(0)
    {
        for (int i = 0;i <= MaxSize;i++)
        {
            heap[i] = 0;
        }
    }

    void Insert(TreeNode* node)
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
            if (node->data >= heap[now / 2]->data) break;
            heap[now] = heap[now / 2];
            now /= 2;
        }
        heap[now] = node;
        return;
    }

    TreeNode* DeleteMin()
    {
        if (size == 0)
        {
            cout << "空堆无法删除" << endl;
            return 0;
        }

        TreeNode* minnode = heap[1];
        TreeNode* k = heap[size];
        size--;

        int now = 1;
        int next = 2;
        for (;next <= size;)
        {
            if (next<size && heap[next]->data > heap[next + 1]->data)
            {
                next++;
            }

            if (k->data < heap[next]->data) break;

            heap[now] = heap[next];
            now = next;
            next *= 2;
        }
        heap[now] = k;
        return minnode;
    }

private:
    const int MaxSize = 99;
    TreeNode* heap[100];
    int size;
};

class HuffmanTree
{
private:
    TreeNode* root;

    void DisplayCore(TreeNode* now)
    {
        if (!now) return;
        cout << now->data;
        if (now->leftChild || now->rightChild)
        {
            cout << "(";
            DisplayCore(now->leftChild);
            if (now->rightChild)
            {
                cout << ',';
                DisplayCore(now->rightChild);
            }
            cout << ')';
        }
    }

    void DestroyCore(TreeNode* now)
    {
        if (!now) return;
        DestroyCore(now->leftChild);
        DestroyCore(now->rightChild);
        delete now;
    }

public:
    HuffmanTree()
        :root(0)
    {
    }

    ~HuffmanTree()
    {
        DestroyHuffmanTree();
    }

    void DispHuffmanTree()
    {
        DisplayCore(root);
        cout << endl;
    }

    void DestroyHuffmanTree()
    {
        DestroyCore(root);
        root = 0;
    }

    void CreateHuffmanTree(MinHeap &h)
    {
        while (h.size>1)
        {
            TreeNode* left = h.DeleteMin();
            TreeNode* right = h.DeleteMin();

            TreeNode* parent = new TreeNode(left->data + right->data);
            parent->leftChild = left;
            parent->rightChild = right;

            h.Insert(parent);
        }

        root = h.DeleteMin();
    }
};


int main()
{
    HuffmanTree ht;
    MinHeap h;

    h.Insert(new TreeNode(1));
    h.Insert(new TreeNode(3));
    h.Insert(new TreeNode(5));
    h.Insert(new TreeNode(7));

    ht.CreateHuffmanTree(h);

    ht.DispHuffmanTree();
}