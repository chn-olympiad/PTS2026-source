#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using Node = pair <int, int>;

const int N = 1e5 + 10;

int c;

int n, m;

vector < int > e[N], dtp[N], son[N];

int mxd[N];

void dfs (int p, int f) {
    mxd[p] = 1;
    for (auto t : e[p]) {
        if (t == f) continue;
        dfs (t, p);
        mxd[p] = max (mxd[p], mxd[t] + 1);
        son[p].push_back (t);
    }

    dtp[mxd[p]].push_back (p);
}

int rnk[N];

bool cmps (int a, int b) { return rnk[a] > rnk[b]; }

bool eq (int a, int b) {
    if (son[a].size () != son[b].size ()) return 0;
    for (int i = 0 ; i < son[a].size () ; i ++)
        if (rnk[son[a][i]] != rnk[son[b][i]]) return 0;
    return 1;
}

bool cmpp (int a, int b) {
    for (int i = 0 ; i < min (son[a].size(), son[b].size()) ; i ++)
        if (rnk[son[a][i]] > rnk[son[b][i]])        return 1;
        else if (rnk[son[a][i]] < rnk[son[b][i]])   return 0;
    return son[a].size() > son[b].size();
}

void init () {

    int s = dtp[1].size();
    
    for (auto p : dtp[1]) rnk[p] = n - dtp[1].size() + 1;

    for (int i = 2 ; i <= n ; i ++) {
        for (auto p : dtp[i]) 
            sort (son[p].begin (), son[p].end (), cmps);
        sort (dtp[i].begin (), dtp[i].end (), cmpp);

        int lst = dtp[i].size() - 1;

        for (int j = dtp[i].size() - 2 ; j >= 0 ; j --) {
            if (! eq (dtp[i][j], dtp[i][lst])) {
                s += lst - j; 
                for (int k = j + 1 ; k <= lst ; k ++)
                    rnk [dtp[i][k]] = n - s + 1;
                lst = j;
            }
        }
        s += lst + 1;
        for (int k = 0 ; k <= lst ; k ++)
            rnk[dtp[i][k]] = n - s + 1;
    }
}

void solve () {
    cin >> n;

    for (int i = 1, f, t ; i < n ; i ++) {
        cin >> f >> t;
        e[f].push_back (t);
        e[t].push_back (f);
    }

    cin >> m;

    for (int i = 1, s, t, x, y, r ; i <= m ; i ++) {
        cin >> s >> t >> x >> y >> r;
        for (int j = 1 ; j <= n ; j ++) 
            dtp[j].clear(), son[j].clear(), rnk[j] = 0;
        dfs (s, 0); init ();
        cout << (rnk[t] <= r) << '\n';
    }
}

signed main () {
    ios :: sync_with_stdio (false);
    cin.tie (0), cout.tie (0);

    freopen ("industry.in", "r", stdin);
    freopen ("industry.out", "w", stdout);

    cin >> c;
    solve ();
}