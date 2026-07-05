#include<bits/stdc++.h>
using namespace std;
namespace sub12
{
    int n, m, st[20];
    vector<int> a, b;
    bool dfs(vector<int> a)
    {
        //return 1;
        if(a.size() == b.size())
        {
            if(a == b) return 1;
            return 0;
        }
        vector<int> nv;
        for(int i = 2; i < a.size(); i++) nv.push_back(a[i]);
        nv.push_back(a[0] ^ a[1]);
        st[n - a.size() + 1] = 1;
        if(dfs(nv)) return 1;
        nv.clear();
        nv.push_back(a[a.size() - 2] ^ a[a.size() - 1]);
        for(int i = 0; i < a.size() - 2; i++) nv.push_back(a[i]);
        st[n - a.size() + 1] = 2;
        if(dfs(nv)) return 1;
        return 0;
    }
    void solve()
    {
        cin >> n >> m;
        a.clear(), b.clear();
        int xorn = 0;
        for(int i = 0, x; i < n; i++) cin >> x, a.push_back(x), xorn ^= x;
        for(int i = 0, x; i < m; i++) cin >> x, b.push_back(x), xorn ^= x;
        if(xorn)
        {
            cout << "No\n";
            return;
        }
        if(dfs(a))
        {
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++) cout << st[i] << ' ';
            cout << '\n';
        }
        else cout << "No\n";
    }
}
namespace sub3
{
    int n, m;
    void solve()
    {
        cin >> n >> m;
        int xorn = 0;
        for(int i = 0, x; i < n; i++) cin >> x, xorn ^= x;
        for(int i = 0, x; i < m; i++) cin >> x, xorn ^= x;
        if(xorn)
        {
            cout << "No\n";
            return;
        }
        cout << "Yes\n";
        for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
        cout << '\n';
    }
}
struct LB{
    int a[40];
    void ins(int x)
    {
        for(int i = 30; i >= 0; i--) if(x & (1 << i))
        {
            if(!a[i])
            {
                a[i] = x;
                break;
            }
            x ^= a[i];
        }
    }
    bool ok(int x)
    {
        for(int i = 30; i >= 0; i--) if(x & (1 << i))
        {
            if(a[i]) x ^= a[i];
        }
        if(!x) return 1;
        return 0;
    }
    void clear() { for(int i = 0; i <= 30; i++) a[i] = 0; }
}lb;
namespace sub456
{
    int n, m, st[1005];
    vector<int> a, b;
    map<vector<int>, int> mp;
    bool check(vector<int> v)
    {
        lb.clear();
        for(auto t : v) lb.ins(t);
        if(lb.ok(b[0]) && lb.ok(b[1])) return 1;
        return 0;
    }
    bool dfs(vector<int> a)
    {
        //cout << a.size() << ' ' << a[0] << ' ' << a[1] << endl;
        //return 1;
        if(a.size() == b.size())
        {
            if(a == b) return 1;
            return 0;
        }
        if(mp.find(a) != mp.end()) return 0;
        mp[a];
        cout << a.size() << ' ' << a[0] << ' ' << a[1] << endl;
        vector<int> nv;
        for(int i = 2; i < a.size(); i++) nv.push_back(a[i]);
        nv.push_back(a[0] ^ a[1]);
        if(check(nv))
        {
            st[n - a.size() + 1] = 1;
            if(dfs(nv)) return 1;
        }
        nv.clear();
        nv.push_back(a[a.size() - 2] ^ a[a.size() - 1]);
        for(int i = 0; i < a.size() - 2; i++) nv.push_back(a[i]);
        if(check(nv))
        {
            st[n - a.size() + 1] = 2;
            if(dfs(nv)) return 1;
        }
        return 0;
    }
    void solve()
    {
        cin >> n >> m;
        int xorn = 0;
        a.clear(), b.clear();
        for(int i = 0, x; i < n; i++) cin >> x, a.push_back(x), xorn ^= x;
        for(int i = 0, x; i < m; i++) cin >> x, b.push_back(x), xorn ^= x;
        if(xorn)
        {
            cout << "No" << endl;
            return;
        }
        if(m == 1)
        {
            cout << "Yes" << endl;
            for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
            cout << endl;
            return;
        }
        mp.clear();
        if(dfs(a))
        {
            cout << "Yes" << endl;
            for(int i = 1; i <= n - m; i++) cout << st[i] << ' ';
            cout << endl;
        }
        else cout << "No" << endl;
    }
}
signed main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, T;
    cin >> c >> T;
    if(c >= 1 && c <= 2) while(T--) sub12::solve();
    else if(c >= 4 && c <= 6) while(T--) sub456::solve();
    else while(T--) sub3::solve();
    return 0;
}
