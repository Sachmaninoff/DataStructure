#include <bits/stdc++.h>
using namespace std;

void dfs(int x, int y);
int n, ans = 0;
int board[14][14] = {0}, temp[14];
vector<int> vis;//优化

int main()
{
    freopen("exp3_input.txt", "r", stdin);
    cin >> n;
    vis = vector<int>(n + 1, 0);
    for (int i = 1; i <= n; i++)
        dfs(1, i);
    cout << ans;
    return 0;
}

int check(int x, int y)
{
    int res = 0;
    for (int i = 1; i < x; i++)
        res += board[i][y];
    for (int i = 1; i < n; i++)
    {
        if (x - i < 1)
            break;
        if (y - i >= 1)
            res += board[x - i][y - i];
        if (y + i <= n)
            res += board[x - i][y + i];
    }
    return res;
}
void dfs(int x, int y)
{
    temp[x] = y;
    if (x == n)
    {
        ans++;
        if (ans <= 3)//前3个答案
        {
            for (int i = 1; i <= n; i++)
                cout << temp[i] << " ";
            cout << endl;
        }
        return;
    }
    board[x][y] = 1;
    vis[y] = 1;
    for (int i = 1; i <= n; i++)
    {
        if (i >= y - 1 && i <= y + 1)
            continue;
        if(vis[i]){
            continue;
        }
        if (!check(x + 1, i))
            dfs(x + 1, i);
    }
    board[x][y] = 0;
    vis[y] = 0;
    return;
}
