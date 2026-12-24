#include <iostream>
#include <stack>
#include <algorithm>
#include <string>
using namespace std;

class Tree;
class TreeNode {
    friend class Tree;
private:
    char data;
    TreeNode* leftChild;
    TreeNode* rightChild;
    TreeNode(char c) : data(c), leftChild(nullptr), rightChild(nullptr) {}
};

class Tree
{
private:
    TreeNode* root;

    TreeNode* CreateCore(const string& str, int& i)
    {
        if (i >= str.size() || str[i] == ',' || str[i] == ')') return 0;

        TreeNode* temp = new TreeNode(str[i]);
        i++;

        if (i < str.size() && str[i] == '(')
        {
            i++;
            temp->leftChild = CreateCore(str, i);
            if (i < str.size() && str[i] == ',') {
                i++;
                temp->rightChild = CreateCore(str, i);
            }
            if (i < str.size() && str[i] == ')')
                i++;
        }

        return temp;
    }

    void DisplayCore(TreeNode* now)
    {
        if (!now) return ;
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

    bool AncestorCore(char x,TreeNode *now,stack<TreeNode*>& s)
    {
        if (!now) return false;

        if (now->data == x)
        {
            return true;
        }
        if (AncestorCore(x, now->leftChild, s) || AncestorCore(x, now->rightChild, s))
        {
            s.push(now);
            return true;
        }

        return false;
    }

    int HeightCore(TreeNode* now)
    {
        if (!now) return 0;
        int leftHeight = HeightCore(now->leftChild);
        int rightHeight = HeightCore(now->rightChild);
        return 1 + max(leftHeight, rightHeight);
    }

    void DestroyCore(TreeNode* now)
    {
        if (!now) return;
        DestroyCore(now->leftChild);
        DestroyCore(now->rightChild);
        delete now;
    }

public:
    Tree()
        :root(0) 
    {}

    ~Tree()
    {
        DestroyBinaryTree(this);
    }

    void CreateBinaryTree(const string& str)
    {
        DestroyBinaryTree(this);
        int i = 0;
        root=CreateCore(str, i);
    }

    void DispBinaryTree()
    {
        DisplayCore(root);
        cout << endl;
    }

    void Ancestor(char x)
    {
        stack <TreeNode*> s;
        bool flag=AncestorCore(x,root,s);

        if (flag)
        {
            cout << x << " 的祖先（包括自己）: ";
            while (!s.empty())
            {
                cout << s.top()->data<<" -> ";
                s.pop();
            }
            cout << x << endl;
        }
        else
        {
            cout << "寻找失败" << x << endl;
        }
    }

    int Height()
    {
        return HeightCore(root);
    }

    void DestroyBinaryTree(Tree* t)
    {
        DestroyCore(t->root);
        t->root = 0;
    }
};

int main() {
    Tree t;

    string str = "A(B(D(,G)),C(E,F))";
    t.CreateBinaryTree(str);

    cout << "二叉树的括号表示串：";
    t.DispBinaryTree();

    t.Ancestor('E');
    t.Ancestor('A');  // 边界测试：根自身

    cout << "二叉树高度：" << t.Height() << endl;

    t.DestroyBinaryTree(&t);
    cout << "销毁后高度：" << t.Height() << endl;

    return 0;
}