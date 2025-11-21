#include<bits/stdc++.h>
#define n 16
using namespace std;
const string s[4] = {"农夫", "狼", "羊", "白菜"};
const int mov[4] = {0b1001, 0b1010, 0b1100, 0b1000};
const int mask[4] = {0b1000, 0b0100, 0b0010, 0b0001};

vector<int> vis;
vector<int> Next;

void printans(int x){
    cout << "北岸: ";
    for(int i = 0; i <= 3; i++){
        if(x & mask[i]){
            cout << s[i] << ' ';
        }
    }
    x ^= 0b1111;
    cout << "南岸: ";
    for(int i = 0; i <= 3; i++){
        if(x & mask[i]){
            cout << s[i] << ' ';
        }
    }
    cout << endl;
}

void dfs(int x){
    int south = x ^ 0b1111;
    if (!(south & 0b1000)){
        if ((south & 0b0110) == 0b0110 || (south & 0b0011) == 0b0011){
            return;
        }
    }
    if (!(x & 0b1000)){
        if ((x & 0b0110) == 0b0110 || (x & 0b0011) == 0b0011){
            return;
        }
    }
    if(x == 0b1111){
        int temp = 0;
        while(1){
            printans(temp);
            if(temp == 0b1111){
                break;
            }
            temp = Next[temp];
        }
        cout << endl;
        return;
    }
    if(vis[x]){
        return;
    }
    vis[x] = 1;
    Next[x] = x ^ mov[3];
    dfs(x ^ mov[3]);
    Next[x] = -1;
    for(int i = 0; i <= 2; i++){
        int temp = x ^ mov[i];
        if(x ^ 0b1000 == x ^ (1 << i)){
            Next[x] = temp;
            dfs(temp);
            Next[x] = -1;
        }
    }
    vis[x] = 0;
}

int main(){
    vis = vector<int>(n + 1, 0);
    Next = vector<int>(n + 1, -1);
    dfs(0);
}