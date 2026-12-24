#include <iostream>
using namespace std;

class Tree;
class TreeNode
{
	friend class Tree;
public:
	TreeNode(int value)
		:data(value),leftChild(0),rightChild(0)
	{}
private:
	int data;
	TreeNode* leftChild;
	TreeNode* rightChild;
};

class Tree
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

    void InsertCore(int value)
    {
        TreeNode* temp = new TreeNode(value);

        if (root == 0)
        {
            root = temp;
            return;
        }

        TreeNode* parent = root;
        TreeNode* now = root;

        while (now!= 0)
        {
            if (now->data == value)
            {
                cout << "节点data=" << value << "已存在" << endl;
                delete temp;
                return;
            }

            parent = now;

            if (now->data > value)
            {
                now = now->leftChild;
            }
            else
            {
                now = now->rightChild;
            }
        }
        
        if (value < parent->data)
        {
            parent->leftChild = temp;
        }
        else
        {
            parent->rightChild = temp;
        }
        return;
    }

    void SearchCore(int value)
    {
        if (root == 0)
        {
            cout << "空树"<<endl;
            return;
        }

        cout << "查找路径:";
        TreeNode* now = root;

        while (now != 0)
        {
            if (now->data == value)
            {
                cout << " "<<now->data << endl;
                cout << "查找成功" << endl;
                return;
            }

            cout << " " << now->data << "->";

            if (now->data > value)
            {
                now = now->leftChild;
            }
            else
            {
                now = now->rightChild;
            }
        }

        cout << endl;
        cout << "查找失败,数据" << value << "不在二叉查找树中" << endl;
        return;
    }
public:
    Tree()
        :root(0)
    {
    }

    ~Tree()
    {
        DestroyBinaryTree();
    }

    void DispBinaryTree()
    {
        DisplayCore(root);
        cout << endl;
    }

    void DestroyBinaryTree()
    {
        DestroyCore(root);
        root = 0;
    }

    void InsertTreeNode(int value)
    {
        InsertCore(value);
    }

    void SearchBinaryTree(int value)
    {
        SearchCore(value);
    }
};

int main()
{
    const int len = 12;
    int a[len] = { 25,18,46,2,53,39,32,4,74,67,60,11 };

    Tree t;

    for (int i : a)
    {
        t.InsertTreeNode(i);
    }
    t.DispBinaryTree();

    t.SearchBinaryTree(60);
}