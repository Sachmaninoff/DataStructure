#include<bits/stdc++.h>
using namespace std;

//输入格式:人数n, 初始密码m, 个人密码a[i]

int n, m;
class person{
    public:
    int number;
    int password;
};
vector<person>p;

int main(){
    freopen("exp4_input.txt", "r", stdin);
    cin >> n >> m;
    p.assign(n + 1, {0, 0});
    for(int i = 1; i <= n; i++){
        int temp;
        cin >> temp;
        p[i] = {i, temp};
    }
    int pt = 0;
    while(n){
        pt = (pt + m) % n;
        if(!pt){
            pt = n;
        }
        cout << p[pt].number << ' ';
        m = p[pt].password;
        n--;
        for(int i = pt; i <= n; i++){
            p[i] = p[i + 1];
        }
        pt--;
    }
    cout << endl;
    return 0;
}