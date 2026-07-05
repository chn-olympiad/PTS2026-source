#include<bits/stdc++.h>
using namespace std;
#define gc getchar
#define pc putchar
#define int long long
int rd() {
    int res = 0, c = gc();
    while (c < 48 || c > 57) c = gc();
    while (48 <= c && c <= 57) res = (res << 3) + (res << 1) + (c ^ 48), c = gc();
    return res;
}
void wr(int x) {
    if (x > 9) wr(x / 10);
    pc(x % 10 + 48);
}
const int maxn = 1e5 + 5;
int c, n, m;
vector<int> g[maxn];
void Read() {
    c = rd(), n = rd();
    for (int i = 1; i < n; i ++) {
        int u = rd(), v = rd();
        g[u].push_back(v);
        g[v].push_back(u);
    }
    m = rd();
}
struct Brute {

string s[2005];
void dfs(int pos, int lst) {
    multiset<string> st;
    for (auto it: g[pos]) if (it != lst) dfs(it, pos), st.insert(s[it]);
    s[pos] = ")";
    for (auto it: st) s[pos] += it;
    s[pos] += '(';
}
void Solve() {
    while (m --) {
        int sq = rd(), tq = rd(), ox = rd(), oy = rd(), r = rd();
        dfs(sq, 0);
        string p = s[tq];
        // for (int i = 1; i <= n; i ++) cout << s[i] << ' ';
        // cout << endl;
        sort(s + 1, s + n + 1);
        wr(s[n - r + 1] <= p), pc('\n');
        // for (int i = 1; i <= n; i ++) cout << s[i] << ' ';
        // cout << endl;
    }
}

};

struct Help {
    int rt;
    int check(int x, int y, int r) {
        if (x == y) return 1;
        if (x == rt) return r > 1;
        if (y == rt) return r > 1;
        return r > 2;
    }
    void Solve() {
        for (int i = 1; i <= n; i ++) if (g[i].size() != 1) rt = i;
        // cerr << rt << '\n';
        // exit(0);
        while (m --) {
            int s = rd(), t = rd(), ox = rd(), oy = rd(), r = rd();
            if (!ox && !oy) wr(check(s, t, r)), pc('\n');
            else if (!ox) {
                int res = check(s, t, r);
                if (s == t) ;
                else {
                    res += check(s, s, r);
                    if (s != rt && t != rt) res += check(s, rt, r);
                }
                wr(res), pc('\n');
            }
            else if (!oy) {
                int res = check(s, t, r);
                if (s == t) ;
                else {
                    res += check(t, t, r);
                    if (s != rt && t != rt) res += check(rt, t, r);
                }
                wr(res), pc('\n');
            }
            else {
                int res;
                if (s == t) res = check(s, t, r);
                else if (s == rt || t == rt) res = check(s, s, r) + check(t, t, r) + check(t, s, r) + check(s, t, r);
                else res = check(s, s, r) + check(t, t, r) + check(t, s, r) + check(s, t, r) + check(rt, s, r) + check(rt, t, r) + check(s, rt, r) + check(t, rt, r) + check(rt, rt, r);
                wr(res), pc('\n');
            }
        }
    }
} hp;
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    Read();
    if (c == 1) {
        Help hp;
        hp.Solve();
    }
    else {
        Brute b;
        b.Solve();
    }
}
/*
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
1
8 10 0 0 3
*/