#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

unordered_map<unsigned long long, int> mp;
vector<int> op, ans;
vector<vector<int>> choose;
int mx;

int counter(unsigned long long x){
    int cnt = 0;
    while (x)
        cnt += x & 1, x >>= 1;
    return cnt;
}

void dfs(unsigned long long st, int dep, int k, int p, int n){
    if (mp.find(st) != mp.end() && mp[st] <= dep)
        return;
    mp[st] = dep;
    if (counter(st) > mx || counter(st) == mx && dep <= ans.size())
        mx = counter(st), ans = op;
    if (dep == p)
        return;
    for (int l = 0; l < choose.size(); l++){
        unsigned long long nst = st;
        for (int i: choose[l])
            for (int j: choose[l])
                if (i != j)
                    nst ^= ((unsigned long long)1) << (i * n - n + j - 1);
        op.push_back(l);
        dfs(nst, dep + 1, k, p, n);
        op.pop_back();
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    mp.clear();
    choose.clear(), op.clear(), ans.clear();
    mx = 0;
    unsigned long long st = 0;
    for (int i = 0; i < m; i++)
        st |= ((unsigned long long)1) << (u[i] * n - n + v[i] - 1), st |= ((unsigned long long)1) << (v[i] * n - n + u[i] - 1);
    for (int i = 0; i < (1 << n); i++){
        if (counter(i) != k)
            continue;
        vector<int> cp;
        for (int j = 0; j < n; j++)
            if (i & (1 << j))
                cp.push_back(j + 1);
        choose.push_back(cp);
    }
    dfs(st, 0, k, p, n);
    report(mx / 2);
    for (int x: ans)
        invert(choose[x]);
}
