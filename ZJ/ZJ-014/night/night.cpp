#include <bits/stdc++.h>
#define ull unsigned long long
using namespace std;
const int N = 255, M = 20002000, TT = 1010, mod = 10000019;
const ull base = 1370000077;
ull pw[M];
int ic, T;
int n, m;
int a[N], b[N];
bool ok;
struct Hash{
    int h[mod], nxt[M], del[M], ct, tot;
    ull vl[M];
    bool add(ull p) {
        int u = p % mod;
        for (int i = h[u]; i; i = nxt[i]) if (vl[i] == p) return 1;
        if (!h[u]) del[++ct] = u;
        ++tot, nxt[tot] = h[u], vl[tot] = p, h[u] = tot;
        return 0;
    }
    void clr() {
        for (int i = 1; i <= ct; ++i) h[del[i]] = 0;
        tot = ct = 0;
        return;
    }
} mp;
int cnt;
vector<int> as, ras;
bool dq[N * 3];
int rdn[TT], rdm[TT];
int rda[TT][N], rdb[TT][N];
vector<vector<int> > myy;
vector<int> yym[TT];
bool ym[TT];
void dfs(int l, int r, ull hsh) {
    // hsh = 0;
    // for (int i = l; i <= r; ++i) hsh = hsh * base + dq[i];
    if (mp.add(hsh * pw[N * 2 - l] * base + r - l + 1) || ok) return;
    // if (mp.add(hsh * base + r - l + 1) || ok) return;
    ++cnt;
    // cnt += (r - l + 1) == n;
    if (r - l + 1 == n) {
        vector<int> ro; ro.resize(n + 1);
        for (int i = 1; i <= n; ++i) ro[i] = dq[l + i - 1];
        ras = as, reverse(ras.begin(), ras.end());
        for (int x : ras) ro.emplace_back(x);
        myy.emplace_back(ro);
        return;
    }
    int x = dq[l]; as.emplace_back(2);
    dq[r + 1] = dq[r + 2] = x, dfs(l + 1, r + 2, hsh + (pw[r + 1] + pw[r + 2] - pw[l]) * x); dq[l] = x, as.pop_back();
    x = dq[r], as.emplace_back(1);
    dq[l - 2] = dq[l - 1] = x, dfs(l - 2, r - 1, hsh + (pw[l - 1] + pw[l - 2] - pw[r]) * x); dq[r] = x, as.pop_back();
    return;
}
void dfss(int len, deque<int> dq) {
    if (ok) return;
    if (len == m) {
        bool rs = 1;
        for (int i = 1; i <= m; ++i) {
            rs &= dq.front() == b[i];
            dq.pop_front();
        }
        if (rs) {
            ras = as;
            ok = 1;
        }
        return;
    }
    int x = dq.front(); dq.pop_front();
    int y = dq.front(); dq.pop_front(); as.emplace_back(1);
    dq.push_back(x ^ y), dfss(len - 1, dq); dq.pop_back(), dq.push_front(y), dq.push_front(x), as.pop_back();
    x = dq.back(); dq.pop_back();
    y = dq.back(); dq.pop_back(); as.emplace_back(2);
    dq.push_front(x ^ y), dfss(len - 1, dq), as.pop_back();
    return;
}
void solve(int _) {
    n = rdn[_], m = rdm[_];
    for (int i = 1; i <= n; ++i) a[i] = rda[_][i];
    for (int i = 1; i <= m; ++i) b[i] = rdb[_][i];
    if (m == 1) {
        int rs = 0;
        for (int i = 1; i <= n; ++i) rs ^= a[i];
        if (rs != b[1]) return puts("No"), void();
        puts("Yes");
        for (int i = 1; i < n; ++i) printf("%d ", 1); puts("");
        return;
    }
    if (m == 2) {
        if (ym[_]) {
            puts("Yes");
            for (int x : yym[_]) printf("%d ", x); puts("");
        }
        else puts("No");
        return;
    }
    deque<int> sb; as.clear(), ok = 0;
    for (int i = 1; i <= n; ++i) sb.push_back(a[i]);
    dfss(n, sb);
    if (ok) {
        puts("Yes");
        for (int x : ras) printf("%d ", x); puts("");
    }
    else puts("No");
    return;
}
vector<int> q2[N];
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    pw[0] = 1;
    for (int i = 1; i < M; ++i) pw[i] = pw[i - 1] * base;
    scanf("%d%d", &ic, &T);
    for (int i = 1; i <= T; ++i) {
        scanf("%d%d", rdn + i, rdm + i);
        for (int j = 1; j <= rdn[i]; ++j) scanf("%d", &rda[i][j]);
        for (int j = 1; j <= rdm[i]; ++j) scanf("%d", &rdb[i][j]);
        if (rdm[i] == 2) q2[rdn[i]].emplace_back(i);
    }
    for (n = 1; n <= 250; ++n) if (!q2[n].empty()) {
        dq[n + 1] = 1, dq[n + 2] = 0;
        ok = cnt = 0, as.clear(), mp.clr(), myy.clear(), dfs(n + 1, n + 2, pw[n + 1]);
        for (int id : q2[n]) {
            for (int kk = 0; kk < myy.size(); ++kk) {
                int rs = 0;
                for (int i = 1; i <= n; ++i) if (myy[kk][i]) rs ^= rda[id][i];
                if (rs == rdb[id][1]) {
                    // printf("OK %d\n", id);
                    ym[id] = 1;
                    for (int i = n + 1; i < myy[kk].size(); ++i) {
                        // printf("%d ", myy[kk][i]);
                        yym[id].emplace_back(myy[kk][i]);
                    }
                    // puts("Push");
                    break;
                }
            }
        }
    }
    for (int i = 1; i <= T; ++i) solve(i);
    return 0;
}