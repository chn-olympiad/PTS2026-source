// #include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fsu tree[p].fsum
#define su tree[p].sum
#define ad tree[p].add
#define ls(p) p << 1
#define rs(p) p << 1 | 1
#define mid ((pl + pr) << 1)

const int N = 1e5 + 10, mod = 998244353;

int a[N];

struct Tree{
    int sum, fsum;
    int add;
}tree[N << 2];

void push_up(int p){
    tree[p] = {
        tree[ls(p)].sum + tree[rs(p)].sum,
        tree[ls(p)].fsum + tree[rs(p)].fsum,
        0
    };
}

void build(int p, int pl, int pr){
    ad = 0;
    if(pl == pr){
        su = a[pl];
        fsu = a[pl] * a[pl] % mod;
    }
    build(ls(p), pl, mid);
    build(rs(p), mid + 1, pr);
    push_up(p);
}

void addtag(int p, int pl, int pr, int d){
    su = (su + d * (pr - pl + 1)) % mod;
    fsu = (((fsu + ((((pr - pl + 1) * d) % mod) * d)) % mod) + 2 * d * su) % mod;
    ad = d;
}

void push_down(int p, int pl, int pr){
    if(ad){
        addtag(ls(p), pl, mid, ad);
        addtag(rs(p), mid + 1, pr, ad);
        ad = 0;
    }
}

void update(int L, int R, int p, int pl, int pr, int d){
    if(L <= pl && R >= pr){
        addtag(p, pl, pr, d);
        return;
    }
    push_down(p, pl, pr);
    if(L <= mid){
        update(L, R, ls(p), pl, mid, d);
    }
    if(R >= mid){
        update(L, R, rs(p), pr, mid + 1, d);
    }
    push_up(p);
}

int query(int L, int R, int p, int pl, int pr, int type){
    if(L <= pl && R >= pr){
        return type==1 ? su : fsu;
    }
    push_down(p, pl, pr);
    int res = 0;
    if(L <= mid){
        res = query(L, R, ls(p), pl, mid, type);
    }
    if(R > mid){
        res = (res + query(L, R, rs(p), mid + 1, pr, type)) % mod;
    }
    return res % mod;
}

int n, m;

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("perm.in", "r", stdin);
    freopen("perm.out", "w", stdout);
    cin >> n >> m;
    for(int i=1;i<=n;i++) cin >> a[i];
    build(1, 1, n);
    while(m --){
        int op;
        cin >> op;
        if(op == 3){
            int x, y, k;
            cin >> x >> y >> k;
            update(x, y, 1, 1, n, k);
        }else{
            int x, y;
            cin >> x >> y;
            cout << query(x, y, 1, 1, n, op) << "\n";
        }
    }
    return 0;
}
/*
alias run14='g++ -std=c++14 -O2 -Wall -Wextra -o a perm.cpp && ./a'

5 2
1 1 1 1 1
3 1 3 2
1 1 4
3 1 4 -2
1 1 3
2 1 3
2 1 4

10
3
3
4
*/