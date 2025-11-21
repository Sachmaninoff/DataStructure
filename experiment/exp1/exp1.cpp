#include<bits/stdc++.h>
using namespace std;

//输入格式:物品数n, 背包容量t, 各物品体积v[i]

int main(){
    freopen("exp1_input.txt", "r", stdin);
    int n, t;
    vector<int> v, dp;
    cin >> n >> t;
    v = vector<int>(n + 1, 0);
    dp = vector<int>(t + 1, 0);
    for(int i = 1; i <= n; i++){
        cin >> v[i];
    }
    dp[0] = 1;
    for(int i = 1; i <= n; i++){
        for(int j = t; j >= 1; j--){
            if(j - v[i] >= 0){
                dp[j] += dp[j - v[i]];
            }
        }
    }
    cout << dp[t] << endl;
}