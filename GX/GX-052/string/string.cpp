#include <bits/stdc++.h>
using namespace std;

#define rep(i, s, t) for(int i = s, rep##i = t; i <= rep##i; ++i)
#define per(i, t, s) for(int i = t, per##i = s; i >= per##i; --i)
#define gc getchar
#define pb push_back
typedef long long ll;

bool m1;

int rd() {
    int x = 0, f = 1;
    char ch = gc();
    while(!isdigit(ch)) {if(ch == '-') f = 0; ch = gc();}
    while( isdigit(ch)) {x = (x << 3) + (x << 1) + (ch ^ 48), ch = gc();}
    return f ? x : -x;
}

int rd01() {
    char ch = gc();
    while(ch != '0' && ch != '1') ch = gc();
    if(ch == '0') return 0;
    else return 1;
}

constexpr int N = 205, MAXK = 3005;
constexpr ll INF = 1e18;
int n, K, a[N];

namespace SOLVE1 {
int  d[N], b[N], c[N];
bool ans;
bool cmp(int n1, int n2) {
    rep(i, 1, min(n1, n2)) {
        if(c[i] < a[i]) return 1;
        else if(c[i] > a[i]) return 0;
    }
    if(n1 < n2) return 1;
    return 0;
}
bool chk(int len) {
    int cnt = 0;
    rep(l, 1, len) rep(r, l, len) {
        rep(i, l, r) c[i - l + 1] = b[i];
        if(cmp(r - l + 1, n)) cnt++;
    }
    if(cnt == K) return 1;
    else return 0;
}
void dfs(int now, int n1) {
    if(ans) return;
    if(now > n1) {
        int p = 0;
        rep(i, 0, n1) {
            p = 0;
            rep(j, 1, i) b[++p] = d[j];
            rep(j, 1, n) b[++p] = a[j];
            rep(j, i + 1, n1) b[++p] = d[j];
            if(chk(n + n1)) {
                rep(i, 1, n + n1) printf("%d", b[i]);
                puts(""); ans = 1;
                return;
            }
        }
        return;
    }
    d[now] = 0; dfs(now + 1, n1);
    if(ans) return;
    d[now] = 1; dfs(now + 1, n1);
}
}
void solve1() {
    using namespace SOLVE1;
    rep(i, 0, 15 - n) {
        ans = 0;
        dfs(1, i);
        if(ans == 1) {
            ans = 0;
            return;
        }
    }
    puts("Impossible");
}

int W(int len) {
    if(len < n) return len * (len + 1) / 2;
    else return n * (n - 1) / 2 + (len - n + 1) * (n - 1);
}
ll dp[N << 2][MAXK], fr[N << 2][MAXK];
void solve2() {
    if(W(n) > K) return puts("Impossible"), void();
    rep(i, 0, 500) rep(j, 0, K) dp[i][j] = INF;
    dp[0][0] = 0;
    rep(i, 1, 500) {
        per(j, K, 0) {
            dp[i][j] = dp[i - 1][j];
            if(j >= W(i)) {
                if(dp[i - 1][j - W(i)] + i < dp[i][j]) {
                    dp[i][j] = dp[i - 1][j - W(i)] + i;
                    fr[i][j] = 1;
                }
            }
        }
    }
    int zn = 500, zK = K;
    bool fst = 1;
    while(zn && zK) {
        if(fr[zn][zK]) {
            if(!fst) printf("1");
            fst = 0;
            rep(i, 1, zn) printf("0");
            zK -= W(zn), zn--;
        } else zn--;
    }
    puts("");
}

bool m2;

void solve(int cs) {
    n = rd(), K = rd();
    rep(i, 1, n) a[i] = rd01();
    if(cs <= 3) return solve1(), void();
    else if(cs <= 6) return solve2(), void();
}

int main() {
    //cerr << (&m2 - &m1) / 1024.0 / 1024.0 << "MB\n";
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int cs = rd(), t = rd();
    while(t--) solve(cs);
    return 0;
}