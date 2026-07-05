#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 250 + 1;
bool flag;
vector<int> a, b;
int id, T, n, m, len, cz[N];
void dfs(int x, vector<int> now)
{
    // for(auto x : now) cout << x << " ";
    // cout << "\n";
    if(flag) return;
    if(x == n - m + 1)
    {
        if(now == b)
        {
            cout << "Yes\n";
            for(int i = 1; i <= len; i++) cout << cz[i] << " ";
            cout << "\n";
            flag = 1;
        }
        return;
    }
    vector<int> cnt = now;
    cz[++len] = 1;
    now.push_back(now[0] ^ now[1]);
    now.erase(now.begin()), now.erase(now.begin());
    dfs(x + 1, now);
    len--;
    cz[++len] = 2;
    cnt.insert(cnt.begin(), cnt[cnt.size() - 1] ^ cnt[cnt.size() - 2]);
    cnt.pop_back(), cnt.pop_back();
    dfs(x + 1, cnt);
    len--;
    return;
}
void solve()
{
    cin >> n >> m;
    a.clear(), b.clear();
    for(int i = 1; i <= n; i++)
    {
        int x;
        cin >> x;
        a.push_back(x);
    }
    for(int i = 1; i <= m; i++)
    {
        int x;
        cin >> x;
        b.push_back(x);
    }
    if(n <= 16 && m <= 16)
    {
        len = 0;
        flag = 0;
        dfs(1, a);
        if(!flag) cout << "No\n";
    }
    else if(m == 1)
    {
        int xorsum = 0;
        for(auto x : a) xorsum ^= x;
        if(xorsum == b[0])
        {
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++) cout << "1 ";
            cout << "\n";
        }
        else cout << "No\n";
    }
    else cout << "No\n";
    return;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> id >> T;
    while(T--) solve();
    return 0;
}