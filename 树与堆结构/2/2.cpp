#include <iostream>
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

    TreeNode* BuildCore(const string& in, const string& pre,
                        int inL,int inR,int preL,int preR)
    {
        if (preL>preR) return 0;
        char rootData = pre[preL];
        int inindex = inL;
        while (inindex <= inR && in[inindex] != rootData) inindex++;

        int leftLen = inindex - inL;

        TreeNode* now = new TreeNode(rootData);
        now->leftChild = BuildCore(in, pre, inL, inindex - 1, preL + 1, preL + leftLen);
        now->rightChild = BuildCore(in, pre, inindex + 1, inR, preL + leftLen + 1, preR);
        return now;
    }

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
    Tree()
        :root(0)
    {
    }

    ~Tree()
    {
        DestroyBinaryTree(this);
    }

    void BuildBinaryTree(const string &in,const string&pre)
    {
        DestroyBinaryTree(this);
        if (in.size() != pre.size() || in.empty())
        {
            root = 0;
            return;
        }
        root = BuildCore(in, pre,0,in.size()-1,0,pre.size()-1);
    }

    void DispBinaryTree()
    {
        DisplayCore(root);
        cout << endl;
    }

    void DestroyBinaryTree(Tree* t)
    {
        DestroyCore(t->root);
        t->root = 0;
    }
};

int main()
{
    string in = "GDHBEIAFJC";
    string pre = "ABDGHEICFJ";
    Tree tree;
    tree.BuildBinaryTree(in, pre);
    tree.DispBinaryTree();
    tree.DestroyBinaryTree(&tree);
    return 0;
}