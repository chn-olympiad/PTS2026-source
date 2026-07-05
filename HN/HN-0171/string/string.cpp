#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e2 + 1;
string s;
bool flag;
int id, T, n, k, len;
void dfs(int x, string now)
{
    if(flag) return;
    if(x == len + 1)
    {
        if(now.find(s) == -1) return;
        int tot = 0;
        for(int l = 0; l < len; l++)
        {
            for(int r = l; r < len; r++)
            {
                string cnt = now.substr(l, r - l + 1);
                if(cnt < s) tot++;
            }
        }
        if(tot == k)
        {
            flag = 1;
            cout << now << "\n";
        }
        return;
    }
    dfs(x + 1, now + '0');
    dfs(x + 1, now + '1');
    return;
}
void solve()
{
    cin >> n >> k >> s;
    if(n <= 15 && k <= 200)
    {
        flag = 0;
        for(len = n; len <= 15; len++) dfs(1, "");
        if(!flag) cout << "Impossible\n";
    }
    else cout << "Impossible\n";
    return;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> id >> T;
    while(T--) solve();
    return 0;
}