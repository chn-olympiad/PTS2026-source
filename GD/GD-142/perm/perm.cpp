#include <algorithm>
#include <iostream>
#include <assert.h>
#include <vector>
#include <tuple>
#include <map>
#include "perm.h"

const int N = 3e4 + 7;

void init(int c, int t) {

}

int fa[N], ans[N];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }
std::vector<int> perm(int n) {
    for(int i = 1; i <= n; ++i) fa[i] = i, ans[i] = 0;
    auto set = [&](int x, int y) {
        ans[x] = y, fa[x] = find(x+1);
    };
    
    std::map<int, int> map;
    auto Q = [&](int l, int r) {
        if(l < 1 || r < l || r > n) {
            // std::cerr << "ILLEGAL PARA: [" << l << ',' << r << "]\n";
            return 0;
        }
        int w = l * n + r;
        if(map.count(w)) return map[w];
        else return map[w] = query(l-1, r-1);
    };
    auto cache = [&](int l, int r, int v) { map[l*n + r] = v; };
    std::vector<std::tuple<int, int, int>> res;

    int l = 1, r = n, a = 1, b = n, now = n; cache(1, n, n);
    while(now > 1) {
        while(Q(a, r) == now) ++a;
        while(Q(l, b) == now) --b;
        int x = Q(a, r), y = Q(l, b);
        res.emplace_back(a-1, b+1, now);
        if(x < y) r = b; else l = a;
        now = std::max(x, y);
        cache(l, r, std::max(x, y));
        cache(a, b, std::min(x, y));
    }
    int p = a == l ? b + 1 : a - 1;
    set(p, 0); int x = p, y = p, z = 1;
    std::reverse(res.begin(), res.end());
    
    for(auto& [l, r, v]: res) {
        int p = l == x ? r : l;
        set(p, z); int q = find(l);
        for(int i = z+1; i < v; ++i)
            set(q, i), q = find(q);
        x = l, y = r, z = v;
    }

    std::vector<int> result(n);
    for(int i = 1; i <= n; ++i)
        result[i-1] = ans[i];

    return result;
}
