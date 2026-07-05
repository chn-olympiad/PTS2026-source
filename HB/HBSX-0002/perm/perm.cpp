#include "perm.h"
#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define sz(x) (int)x.size()
#define pb push_back
using namespace std;

template<typename T> void chkmn(T &x, T y) {x = y < x ? y : x;}
template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}

void init(int c, int t) { return;}

const int MAXN = 3e4 + 5;

int val[MAXN], pos[MAXN];

int qry(int l, int r) {
    if (l > r) return 0;
    return query(l, r);
}

vector<int> perm(int n) {
    memset(val, -1, sizeof val);
    memset(pos, -1, sizeof pos);
    int lst = n;
    for (int i = n - 1; i >= 0; i--) {
        int v = query(0, i - 1);
        if (v < lst) val[i] = v, pos[v] = i, lst = v;
        if (!v) break;
    }
    lst = n;
    for (int i = 0; i < pos[0]; i++) {
        int v = query(i + 1, n - 1);
        if (v < lst) val[i] = v, pos[v] = i, lst = v;
    }
    int l = pos[0], r = pos[0];
    vector<int> bin;
    for (int i = 1; i < n; i++) {
        if (pos[i] == -1) {
            int x = bin.back();
            bin.pop_back(), val[x] = i;
            continue;
        }
        if (pos[i] < l) {
            for (int j = pos[i] + 1; j < l; j++) bin.pb(j);
            l = pos[i];
        }
        else {
            for (int j = r + 1; j < pos[i]; j++) bin.pb(j);
            r = pos[i];
        }
    }
    vector<int> ans;
    for (int i = 0; i < n; i++) ans.pb(val[i]);
    return ans;
}