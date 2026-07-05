#include <algorithm>
#include <iostream>
#include <cstring>
#include <climits>
#include <stdio.h>
#include <vector>
#include <cmath>
#define ll long long
#define pb push_back
#define endl '\n'

using namespace std;
const int N = 1e5 + 9;
int c, n, pos, d[N];
vector <int> a, b;

inline int f(int x, int y) {
    if (x == pos) {
        if (y == pos)
            return 1;
        return 2;
    }else {
        if (x == y)
            return 1;
        if (y == pos)
            return 2;
        return 3;
    }
}

vector <int> ans;
inline vector<int> ch(int x, int y) {
    ans.clear();
    if (x == y) {
        ans.pb(x);
        return ans;
    }
    if (x == pos || y == pos) {
        ans.pb(x); ans.pb(y);
        return ans;
    }
    ans.pb(x); ans.pb(y);
    ans.pb(pos);
    return ans;
}

int main() {

    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    cin >> c >> n;
    for (int i = 1; i < n; i ++) {
        int u, v;
        cin >> u >> v;
        d[u] ++;
        d[v] ++;
    }
    for (int i = 1; i <= n; i ++) 
        if (d[i] == n - 1)
            pos = i;

    int m, s, t, o1, o2, r;
    cin >> m;
    while (m --) {
        cin >> s >> t >> o1 >> o2 >> r;
        a.clear(); b.clear();
        if (o1 == 0) a.pb(s);
        else a = ch(s, t);
        if (o2 == 0) b.pb(t);
        else b = ch(s, t);
        int rans = 0;
        for (auto i: a)
            for (auto j: b)
                if (f(i, j) <= r)
                    rans ++;
        cout << rans << endl;
    }

    return 0;
}