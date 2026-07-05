#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 505;
int n, m, k;
bool mp[N][N], f[N][N];
int calc() {
    bool sgn = 0;
    memcpy(f, mp, sizeof(f));
    for (int i=2; i<=n; ++i)
        for (int j=i+1; j<=n; ++j)
            if (!f[i][j]) f[i][j] = 1, f[1][i] ^= 1, f[1][j] ^= 1, sgn ^= 1;
    int cnt = 0, sum = 0;
    for (int i=2; i<=n; ++i) cnt += !f[1][i];
    for (int i=1; i<=n; ++i)
        for (int j=i+1; j<=n; ++j) sum += f[i][j];
    if (sgn) {
        if (!cnt) sum -= 3, cnt += 2;
        else if (cnt == 1) sum -= 1;
        else sum += 1, cnt -= 2;
    }
    int num = cnt / 4;
    sum += num * 2;
    return sum;
}

bool oper[N][N];
void solve3() {
    memset(oper, 0, sizeof(oper));
    for (int i=2; i<=n; ++i)
        for (int j=i+1; j<=n; ++j)
            if (!mp[i][j]) oper[i][j] = 1, mp[i][j] = 1, mp[1][i] ^= 1, mp[1][j] ^= 1;
    vector<int> id; int sum = 0;
    for (int i=2; i<=n; ++i) if (!mp[1][i]) id.push_back(i);
    for (int i=1; i<=n; ++i)
        for (int j=i+1; j<=n; ++j) sum += mp[i][j];
    for (int i=1; i<id.size(); i+=2)
        ++sum, oper[id[i - 1]][id[i]] ^= 1;
    report(sum);
    for (int i=1; i<n; ++i)
        for (int j=i+1; j<=n; ++j)
            if (oper[i][j]) invert({1, i, j});
}

void solve1() {
    vector<vector<int> > vec;
    for (int i=0; i<(1<<n); ++i) if (__builtin_popcount(i) == k) {
        vector<int> res;
        for (int j=0; j<n; ++j)
            if ((i >> j) & 1) res.push_back(j + 1);
        vec.push_back(res);
    }
    int sz = vec.size();
    random_shuffle(vec.begin(), vec.end());
    while (vec.size() > 16) vec.pop_back(), --sz;
    int sum = -1, ans;
    for (int i=0; i<(1<<sz); ++i) {
        for (int j=1; j<=n; ++j)
            for (int k=j+1; k<=n; ++k) f[j][k] = mp[j][k];
        for (int j=0; j<sz; ++j)
            if ((i >> j) & 1) {
                for (int k=0; k<vec[j].size(); ++k)
                    for (int l=k+1; l<vec[j].size(); ++l) f[vec[j][k]][vec[j][l]] ^= 1;
            }
        int tmp = 0;
        for (int j=1; j<=n; ++j)
            for (int k=j+1; k<=n; ++k) tmp += f[j][k];
        if (tmp > sum) sum = tmp, ans = i;
    }
    for (int j=0; j<sz; ++j) if ((ans >> j) & 1) invert(vec[j]);
}

void init(int c, int t) {
    return;
}
void starmap(int _n, int _m, int _k, int p, vector<int> u, vector<int> v) {
    n = _n, m = _m, k = _k;
    memset(mp, 0, sizeof(mp));
    for (int i=0; i<m; ++i) mp[u[i]][v[i]] = 1;
    if (k == 2) {
        report(n * (n - 1) / 2);
        for (int i=1; i<=n; ++i)
            for (int j=i+1; j<=n; ++j)
                if (!mp[i][j]) invert({i, j});
        return;
    } else if (k == 3) return solve3();
    else if (!(k & 1)) {
        int tot = n * (n - 1) / 2;
        if ((k * (k - 1) / 2) & 1) report(tot);
        else report(((tot - m) & 1) ? tot - 1 : tot);
    } else {
        int ret = calc();
        for (int i=1; i<=k; ++i)
            for (int j=i+1; j<=k; ++j) mp[i][j] ^= 1;
        report(max(ret, calc()));
    }
    if (n <= 18) solve1();
}
