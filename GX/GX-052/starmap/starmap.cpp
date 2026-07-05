#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

#define rep(i, s, t) for(int i = s, rep##i = t; i <= rep##i; ++i)
#define per(i, t, s) for(int i = t, per##i = s; i >= per##i; --i)
#define pb push_back

void init(int c, int t) {
    return;
}

constexpr int N = 505;
bool C[N][N];

int ans[N], mxd, o[N];

int calc(const int n, const int k) {

    if(!(k & 1)) {
        int f = 0;
        rep(i, 1, n) f ^= o[i];
        if(f) return 0;
    }

    int cnt = 0;
    rep(i, 1, n) rep(j, i + 1, n) cnt += (o[i] ^ o[j]) ^ C[i][j];
    return cnt;
}

void dfs(int now, const int n, const int k) {
    if(now > n) {
        int d = calc(n, k);
        if(d > mxd) {
            mxd = d;
            rep(i, 1, n) ans[i] = o[i];
        }
        return;
    }
    o[now] = 0; dfs(now + 1, n, k);
    o[now] = 1; dfs(now + 1, n, k);
}

void updateTwo(int u, int v, const int n, const int k) {
    int cnt = k - 1;
    vector<int> V;
    rep(i, 1, n) {
        if(cnt && (i != u) && (i != v)) V.pb(i), cnt--;
    }
    vector<int> V1 = V;
    V1.pb(u);
    invert(V1);
    vector<int> V2 = V;
    V2.pb(u);
    invert(V2);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {

    rep(i, 0, m - 1) {
        C[u[i]][v[i]] = C[v[i]][u[i]] = 1;
    }

    mxd = 0;
    dfs(1, n, k);
    
    report(mxd);

    vector<int> A;
    rep(i, 1, n) if(ans[i]) A.pb(i);

    printf("%d\n", mxd);
    for(auto i : A) printf("%d ", i);
    puts("");
    
    int an = A.size();
    if(an == k) {
        invert(A);
    } else if(an < k) {
        vector<int> B = A; int cnt = k - B.size();
        rep(i, 1, n) if(cnt && (!ans[i])) cnt--, B.pb(i);
        invert(B);
        cnt = (k - B.size()) / 2;
        while(cnt--) {
            int u = B.back(); B.pop_back();
            int v = B.back(); B.pop_back();
            updateTwo(u, v, n, k);
        }
    } else if(an > k) {
        vector<int> B = A;
        while(B.size() > k) B.pop_back();
        invert(B);
        while(A.size() > B.size()) {
            int u = A.back(); A.pop_back();
            int v = A.back(); A.pop_back();
            updateTwo(u, v, n, k);
        }
    }

    rep(i, 1, n) rep(j, 1, n) C[i][j] = 0;
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}
