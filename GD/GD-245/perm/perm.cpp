#include <bits/stdc++.h>
#include "perm.h"
#define fi first
#define endl '\n'
#define se second
#define il inline
#define pb push_back
#define INF 0x3f3f3f3f
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
typedef long long ll;
typedef pair<int, int> pii;
const int N = 3e4 + 10;
void init(int c, int t) { return; }
int vis[N];
vector<int> perm(int n)
{
    if (n == 1) return vector<int>(1, 1);
    vector<int> res(n, n + 1);
    vector<pair<int, pii>> v;
    for (int i = 0; i <= n; i++) vis[i] = 0;
    int pos = 0;
    for (int i = n - 1, cur = n, lst = -1; i >= 1; i--)
    {
        int x = query(0, i - 1);
        if (x != cur)
        {
            res[i] = x, cur = x;
            vis[x] = 1;
            if (lst != -1)
                v.pb({res[lst], {i + 1, lst - 1}});
            lst = i;
        }
        if (cur == 0) pos = i;
        if (cur == 0) break;
    }
    for (int i = 0, cur = n, lst = -1; i < n - 1; i++)
    {
        int x;
        if (i < pos) x = query(i + 1, n - 1);
        else x = 0;
        if (x != cur)
        {
            res[i] = x, cur = x;
            vis[x] = 1;
            if (lst != -1)
                v.pb({res[lst], {lst + 1, i - 1}});
            lst = i;
        }
        if (cur == 0) break;
    }
    sort(v.begin(), v.end(), greater<pair<int, pii>>());
    vector<int> num;
    for (int i = n - 1; i >= 0; i--)
        if (!vis[i])
            num.pb(i);
    int cur = 0;
    for (int i = 0; i < v.size(); i++)
    {
        int l = v[i].se.fi, r = v[i].se.se;
        for (int j = l; j <= r; j++)
            res[j] = num[cur++];
    }
    return res;
}
