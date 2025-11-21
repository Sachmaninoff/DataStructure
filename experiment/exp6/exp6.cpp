#include<bits/stdc++.h>
using namespace std;
class Node{
    public:
    int value;
    Node *left, *right, *father = nullptr;
    Node(int v = 0, Node *l = nullptr, Node *r = nullptr){
        value = v;
        left = l;
        right = r;
    }
};

class BSTree{
    public:
    Node *head = nullptr;
    double avrdepth = 0;
    int n = 0;
    int sumdepth = 0;

    void buildtree(vector<int> &a){
        n = a.size();
        for(auto x : a){
            if(head == nullptr){
                head = new Node(x);
                continue;
            }
            Node *pt = head;
            while(1){
                if(pt -> value > x){
                    if(pt -> left == nullptr){
                        pt -> left = new Node(x);
                        pt -> left -> father = pt;
                        break;
                    }
                    else{
                        pt = pt -> left;
                    }
                }
                else{
                    if(pt -> right == nullptr){
                        pt -> right = new Node(x);
                        pt -> right -> father = pt;
                        break;
                    }
                    else{
                        pt = pt -> right;
                    }
                }
            }
        }
    }
    
    void destroy(Node *node){
        if(!node){
            return;
        }
        destroy(node -> left);
        destroy(node -> right);
        delete node;
    }
    ~BSTree(){
        destroy(head);
    }

    void dfs(int x, Node *node){//x = depth of current node
        if(!node){
            return;
        }
        dfs(x + 1, node -> left);
        printf("%d ", node -> value);
        sumdepth += x;
        dfs(x + 1, node -> right);
    }

    Node *findx(int x){
        Node *pt = head;
        while(pt){
            if(pt -> value == x){
                return pt;
            }
            if(pt -> value > x){
                pt = pt -> left;
            }
            else if(pt -> value < x){
                pt = pt -> right;
            }
        }
        return nullptr;
    }
    void delx(int x){
        Node *node = findx(x);
        if(!node){
            printf("无%d\n", x);
            return;
        }
        if(!node -> right && !node -> left){
            if(node == head){
                head = nullptr;
            }
            else if(node -> father -> left == node){
                node -> father -> left = nullptr;
            }
            else{
                node -> father -> right = nullptr;
            }
            delete node;
        }
        else if(!node -> right){
            if(node == head){
                head = node -> left;
                head -> father = nullptr;
            }
            else if(node -> father -> left == node){
                node -> father -> left = node -> left;
            }
            else{
                node -> father -> right = node -> left;
            }
            delete node;
        }
        else if(!node -> left){
            if(node == head){
                head = node -> right;
                head -> father = nullptr;
            }
            else if(node -> father -> left == node){
                node -> father -> left = node -> right;
            }
            else{
                node -> father -> right = node -> right;
            }
            delete node;
        }
        else{
            auto pt = node -> right;
            while(pt -> left){
                pt = pt -> left;
            }
            node -> value = pt -> value;
            if(pt -> father -> left == pt){
                pt -> father -> left = pt -> right;
            }
            else{
                pt -> father -> right = pt -> right;
            }
            delete pt;
        }
        dfs(1, head);
        cout << endl;
    }
};

int main(){
    vector<int> a;
    ifstream fin("exp6_input.txt");
    int num;
    while (fin >> num) {
        a.push_back(num);
    }
    BSTree tree;
    tree.buildtree(a);
    tree.dfs(1, tree.head);
    tree.avrdepth = tree.sumdepth / double(tree.n);
    cout << endl;
    printf("平均查找长度:%.2lf\n输入删除节点值:\n", tree.avrdepth);
    int temp;
    cin >> temp;
    tree.delx(temp);
    return 0;
}