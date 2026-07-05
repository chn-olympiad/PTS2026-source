#include <bits/stdc++.h>
using namespace std;

#define rep(i, s, t) for(int i = s, rep##i = t; i <= rep##i; ++i)
#define per(i, t, s) for(int i = t, per##i = s; i >= per##i; --i)
#define gc getchar
#define pb push_back
#define pf push_front
typedef long long ll;

int rd() {
    int x = 0, f = 1;
    char ch = gc();
    while(!isdigit(ch)) {if(ch == '-') f = 0; ch = gc();}
    while( isdigit(ch)) {x = (x << 3) + (x << 1) + (ch ^ 48), ch = gc();}
    return f ? x : -x;
}

bool m1;

constexpr int N = 255;
int n, m, a[N], b[N];


int op[N]; bool ans = 0;
void dfs(int now) {
    if(ans) return;
    if(now == (n - m + 1)) {
        list<int> A;
        rep(i, 1, n) A.pb(a[i]);
        rep(i, 1, n - m) {
            if(op[i] == 1) {
                int x = A.front(); A.pop_front();
                int y = A.front(); A.pop_front();
                A.pb(x ^ y);
            } else if(op[i] == 2) {
                int x = A.back(); A.pop_back();
                int y = A.back(); A.pop_back();
                A.pf(x ^ y);
            }
        }
        bool f = 1;
        rep(i, 1, m) {
            if(A.front() != b[i]) {
                f = 0; break;
            }
            A.pop_front();
        }
        if(f) {
            ans = 1;
            puts("Yes");
            rep(i, 1, n - m) printf("%d ", op[i]);
            puts("");
            return;
        }
        return;
    }
    op[now] = 1; dfs(now + 1);
    op[now] = 2; dfs(now + 1);
}

void solve(int cs) {
    n = rd(), m = rd();
    rep(i, 1, n) a[i] = rd();
    rep(i, 1, m) b[i] = rd();
    if(cs <= 2) {
        dfs(1);
        if(!ans) puts("No");
        ans = 0;
    } else if(cs == 3) {
        int S = 0;
        rep(i, 1, n) S ^= a[i];
        if(S == b[1]) {
            puts("Yes");
            rep(i, 1, n - 1) printf("1 ");
            puts("");
        } else puts("No");
    } else {
        int S1 = 0, S2 = 0;
        rep(i, 1, n) S1 ^= a[i];
        rep(i, 1, n) S2 ^= a[i];
        if(S1 == S2) {
            puts("Yes");
            rep(i, 1, n - 1) printf("1 ");
            puts("");
        } else puts("No");
    }
}

bool m2;

int main() {
    //cerr << (&m2 - &m1) / 1024.0 / 1024.0 << "MB\n";
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int cs = rd(), t = rd();
    while(t--) solve(cs);
    return 0;
}