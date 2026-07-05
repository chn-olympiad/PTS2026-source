#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 5e2 + 7;

vector<int> now, vec;

bitset<N> e[N];

int delta;

void init(int c, int t) {
    return;
}

void dfs(int x, int k, int res) {
    if (!x) {
        if (!k && res > delta)
            delta = res, vec = now;

        return;
    }

    dfs(x - 1, k, res);

    if (k) {
        for (int it : now)
            res += (e[x].test(it) ? -1 : 1);

        now.emplace_back(x);
        dfs(x - 1, k - 1, res);
        now.pop_back();
    }
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for (int i = 1; i <= n; ++i)
        e[i].reset();

    for (int i = 0; i < m; ++i)
        e[u[i]].set(v[i]), e[v[i]].set(u[i]);

    vector<vector<int> > ans;

    if (k == 3) {
        while (p--) {
            vec.clear(), delta = 0;

            for (int i = 1; i <= n && delta < 3; ++i)
                for (int j = i + 1; j <= n && delta < 3; ++j) {
                    bitset<N> now = ~e[i] & ~e[j];
                    now.reset(0), now.reset(i), now.reset(j);
                    int p = now._Find_first();

                    if (p <= n)
                        delta = (e[i].test(j) ? 1 : 3), vec = vector<int>{i, j, p};
                }
        }
    } else {
        while (p--) {
            vec.clear(), delta = 0;
            dfs(n, k, 0);

            if (vec.empty())
                break;

            reverse(vec.begin(), vec.end()), ans.emplace_back(vec);

            for (int i = 0; i < k; ++i)
                for (int j = i + 1; j < k; ++j)
                    e[vec[i]].flip(vec[j]), e[vec[j]].flip(vec[i]);
        }
    }

    int sum = 0;

    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            sum += e[i].test(j);

    report(sum);

    for (vector<int> it : ans)
        invert(it);
}
