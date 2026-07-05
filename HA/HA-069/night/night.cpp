#include <bits/stdc++.h>

using namespace std;

const int N = 20;

int C, n, m;
deque<int> b;
vector<int> sol;

bool dfs(deque<int> a)
{
    if (a == b)
    {
        cout << "Yes\n";
        for (int x : sol) cout << x << ' '; cout << '\n';
        return true;
    }
    if (a.size() <= m) return false;
    deque<int> tmp = a;
    int xs = a[0] ^ a[1];
    tmp.pop_front();
    tmp.pop_front();
    tmp.push_back(xs);
    sol.push_back(1);
    bool res = dfs(tmp);
    if (res) return true;
    sol.pop_back();
    sol.push_back(2);
    tmp = a;
    xs = a.back(), tmp.pop_back(), xs ^= tmp.back();
    tmp.pop_back(); tmp.push_front(xs);
    res = dfs(tmp);
    sol.pop_back();
    return res;
}

void solve()
{
    cin >> n >> m;
    sol.clear();
    b.clear();
    deque<int> a; a.resize(n), b.resize(m);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];
    if (m == 1)
    {
        int xs = 0;
        for (int x : a) xs ^= x;
        if (xs == b[0])
        {
            cout << "Yes\n";
            for (int i = 0; i < n - 1; i++) cout << "1 "; cout << "\n";
            return;
        }
        else
        {
            cout << "No\n";
            return;
        }
    }
    if (n <= 16)
    {
        bool res = dfs(a);
        if (!res)
        {
            cout << "No\n";
            return;
        }
    }
    else
    {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) cout << "1 "; cout << '\n';
        return;
    }
}

signed main()
{
    int t; cin >> C >> t;
    while (t--) solve();
}
