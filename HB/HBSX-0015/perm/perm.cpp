#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
const int maxn = 1e5+5;

void init(int c, int t) {
    return;
}

struct segnode{
    int mn;
    segnode():mn(-1e9){ch[0] = ch[1] = 0;}
    void push_up(segnode a, segnode b){
        return mn = min(a.mn, b.mn), void();
    }
    int ch[2];
};

struct segtree{
    segnode tr[maxn << 2];
    int sz, rt;
    void build(int &x, int l, int r, vector<int> &a){
        x = ++sz;
        tr[x] = segnode();
        if(l == r){
            tr[x].mn = a[l];
            return ;
        }
        int mid = l + r >> 1;
        build(tr[x].ch[0], l, mid, a);
        build(tr[x].ch[1], mid + 1, r, a);
        tr[x].push_up(tr[tr[x].ch[0]], tr[tr[x].ch[1]]);
        return ;
    }
    void update(int pt, int k, int l, int r, int x){
        if(l == r){
            tr[x].mn = k;
            return ;
        }
        int mid = l + r >> 1;
        if(pt <= mid) update(pt, k, l, mid, tr[x].ch[0]);
        else update(pt, k, mid + 1, r, tr[x].ch[1]);
        tr[x].push_up(tr[tr[x].ch[0]], tr[tr[x].ch[1]]);
        return ;
    }
    int query(int lt, int rt, int l, int r, int x){
        if(tr[x].mn != -1) return -1;
        if(l == r) return tr[x].mn == -1?l:-1;
        if(lt <= l && r <= rt){
            int mid = l + r >> 1;
            int ans = query(lt, rt, l, mid, tr[x].ch[0]);
            if(ans != -1) return ans;
            else return query(lt, rt, mid + 1, r, tr[x].ch[1]);
        }
        int mid = l + r >> 1;
        int ans = -1;
        if(lt <= mid && tr[tr[x].ch[0]].mn == -1){
            ans = query(lt, rt, l, mid, tr[x].ch[0]);
            if(ans != -1) return ans;
        }
        return query(lt, rt, mid + 1, r, tr[x].ch[1]);
    }
}tree;

int lt[maxn], rt[maxn];
int sum[maxn];

std::vector<int> perm(int n) {
    vector<int> ans(n);
    for(int i = 0;i < n;i++) ans[i] = -1;
    int p0 = -1;
    int cur = n, las = 0;
    lt[0] = rt[0] = -1;
    for(int i = 0;i < n;i++){
        lt[i] = 0, rt[i] = n;
    }
    for(int i = 1;i < n;i++){
        las = cur;
        cur = query(i, n - 1);
        if(las == cur) continue;
        ans[i - 1] = cur;
        for(int j = cur + 1;j < las;j++){
            lt[j] = i;
        }
        if(cur == 0){
            p0 = i - 1; break;
        }
    }
    if(p0 == -1) p0 = n - 1;
    ans[p0] = 0;
    cur = n, las = 0;
    for(int i = n - 2;i >= p0;i--){
        las = cur;
        cur = query(0, i);
        if(las == cur) continue;
        ans[i + 1] = cur;
        for(int j = cur + 1;j < las;j++){
            rt[j] = i;
        }
    }
    tree.build(tree.rt, 0, n - 1, ans);
    for(int i : ans) if(i != -1) lt[i] = rt[i] = -1;
    vector<int> id;
    for(int i = 0;i < n;i++) sum[i] = ans[i] == -1;
    for(int i = 1;i < n;i++) sum[i] += sum[i - 1];
    for(int i = 0;i < n;i++) if(lt[i] != -1) id.push_back(i);
    sort(id.begin(), id.end(), [&](int x, int y){
        return sum[rt[x]] - sum[lt[x] - 1] < sum[rt[y]] - sum[lt[y] - 1];
    });
    for(int i : id){
        if(lt[i] == -1) continue;
        int j = tree.query(lt[i], rt[i], 0, n - 1, tree.rt);
        assert(j != -1);
        ans[j] = i;
        tree.update(j, i, 0, n - 1, tree.rt);
    }
    // for(int i : ans) cout << i << ' ';
    // cout << '\n';
    for(int i = 0;i < n;i++) sum[i] = 0, lt[i] = 0, rt[i] = 0;
    tree.sz = 0;
    return ans;
}

// ~100'?