#include <bits/stdc++.h>

using namespace std;

typedef long long ll; 
#define pbk push_back
#define mkp make_pair
#define fst first
#define sec second

const int maxn = 205, maxm = 20005;
int n, k, a[maxn], nxt[maxn]; 
struct Line{ int l, r; Line() {} Line(int _l, int _r) : l(_l), r(_r) {} };

namespace Case1 // brute force
{ 
int res[maxn], flg, len, cnt = 0;
Line b[maxm]; 
inline bool _cmp(const Line& x, const Line& y) { for (int p1 = x.l, p2 = y.l; p1 <= x.r && p2 <= y.r; ++p1, ++p2) if (res[p1] != res[p2]) return res[p1] < res[p2]; return x.r - x.l < y.r - y.l; }
inline void _init() { cnt = 0; for (int i = 1; i <= len; ++i) for (int j = i; j <= len; ++j) { b[++cnt] = Line(i, j); } }
inline void _debugPrint() { for (int i = 1; i <= len; ++i) cout << res[i]; cout << endl; }
inline bool _debugCheck() { for (int i = 1; i <= len - n + 1; ++i) { int o = 1; for (int j = 1; j <= n; ++j) { if (res[i + j - 1] != a[j]) { o = 0; break; } } if (o) { return 1; } } return 0; }
inline bool _chk()
{
    // _debugPrint();
    sort(b + 1, b + cnt + 1, _cmp);
    if (!_cmp(b[k], b[k + 1]) || !(b[k + 1].r - b[k + 1].l + 1 == n)) { return 0; } 
    for (int p = 1; p <= n; ++p) { if (a[p] != res[b[k + 1].l + p - 1]) { return 0; } } return 1;  
}
inline void _dfs(int x, int p, int hav)
{
    // if (x > len) { if (_debugCheck()) flg = !_chk(); return; }
    if (x > len) { if (hav) { flg = !_chk();} return; }
    int nx = x + 1, np;
    if (flg) { res[x] = 0; np = p; while (0 != a[np + 1] && np) np = nxt[np]; if (a[np + 1] == 0) ++np; _dfs(nx, np % n, hav || (np == n)); } 
    if (flg) { res[x] = 1; np = p; while (1 != a[np + 1] && np) np = nxt[np]; if (a[np + 1] == 1) ++np; _dfs(nx, np % n, hav || (np == n)); }
}
inline void _print() { if (!flg) { for (int i = 1; i <= len; ++i) cout << res[i]; cout << "\n"; } else { cout << "Impossible\n"; } } 
inline void calc() { len = n - 1; flg = 1; while (flg && len <= 15) { ++len; _init(); if (cnt <= k) { continue; } _dfs(1, 0, 0); } _print(); } 
}

inline void work(int C)
{
    cin >> n >> k; char ch;  
    for (int i = 1; i <= n; ++i) { cin >> ch; a[i] = ch - '0'; }
    nxt[1] = 0; 
    for (int i = 2, j = 0; i <= n; ++i) { while (a[i] != a[j + 1] && j) j = nxt[j]; if (a[j + 1] == a[i]) j++; nxt[i] = j; }
    if (C == 1 || C == 2 || C == 3) { Case1::calc(); }
}

int main()
{
    ios::sync_with_stdio(0); 
    cin.tie(0); cout.tie(0); 
    freopen("string.in", "r", stdin); 
    freopen("string.out", "w", stdout);
    int _c, _t; cin >> _c >> _t; 
    while (_t--) { work(_c); }
    return 0; 
}