#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;

int c, t;
void init(int _c, int _t){
    c = _c, t = _t;
}

int ask(int l, int r){
    if (l >= r) return 0;
    return query(l, r - 1);
}
vector <int> perm(int n){
    vector <int> L(n + 1, 0), R(n + 1, 0);
    L[0] = R[n] = n;
    int zp;
    for (int i = 1; i <= n; i++){
        L[i] = ask(i, n);
        if (L[i] == 0){
            zp = i - 1;
            break;
        }
    }
    for (int i = n - 1; i > zp; i--){
        R[i] = ask(0, i);
        if (R[i] == 0) break;
    }
    vector <int> res(n, -1);
    res[zp] = 0;
    int pl = n, pr = 0, now = 0;
    while (1){
        while (L[pl] <= now) pl--;
        while (R[pr] <= now) pr++;
        if (L[pl] == n and R[pr] == n) break;
        assert(L[pl] != R[pr]);
        if (L[pl] < R[pr]){
            now = L[pl];
            while (L[pl] <= now) pl--;
            res[pl] = now;
        } else {
            now = R[pr];
            while (R[pr] <= now) pr++;
            res[pr - 1] = now;
        }
    }
    vector <bool> used(n, 0);
    set <int> rest;
    for (int i = 0; i < n; i++){
        if (res[i] == -1) rest.insert(i);
        else used[res[i]] = 1;
    }
    int last = zp;
    for (int i = zp - 1; i >= 0; i--){
        if (res[i] != -1){
            auto it = rest.upper_bound(last);
            for (int j = res[last] + 1; j < res[i]; j++){
                if (!used[j]){
                    res[*it] = j;
                    it = rest.erase(it);
                }
            }
            last = i;
        }
    }
    auto it = rest.begin();
    for (int j = res[last] + 1; j < n; j++){
        if (!used[j]){
            res[*it] = j;
            it = rest.erase(it);
        }
    }

    return res;
}
//chennie bless me