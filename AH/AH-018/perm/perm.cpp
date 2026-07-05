#include <bits/stdc++.h>
#include "perm.h"
//define filename "perm"
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)
using namespace std;

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3fll
#define pii pair<int, int>
#define all(v) v.begin(), v.end()

template<class T> bool vmin(T &a, T b) { return b < a ? (a = b, 1) : 0; }
template<class T> bool vmax(T &a, T b) { return b > a ? (a = b, 1) : 0; }
template<class T> void clear(T &a) { T().swap(a); }

int Type;

const int N = 3e4 + 5;

void init(int c, int t) {

}

int tr[N << 2], tag[N << 2];
void up(int p) {
    tag[p] = tag[p << 1] + tag[p << 1 | 1];
}
int mark[N];
void build(int p, int l, int r) {
    tag[p] = 0, tr[p] = -1;
    if(l == r) {
        mark[l] = 0;
        return;
    }
    int mid = l + r >> 1;
    build(p << 1, l, mid), build(p << 1 | 1, mid + 1, r);
}
void update(int p, int l, int r, int idx, int v) {
    if(l == r) {
        tr[p] = v;
        mark[v] = 1;
        tag[p] = 1;
        //cerr << "dududu " << idx << ' ' << v << '\n';
        return;
    }
    int mid = l + r >> 1;
    if(mid >= idx) update(p << 1, l, mid, idx, v);
    else update(p << 1 | 1, mid + 1, r, idx, v);
    up(p);
}

int cur, n, upper;
void work(int p, int l, int r, int ql, int qr) {
    if(cur > upper) return;
    if(l == ql && r == qr) {
        if(tag[p] == r - l + 1) return;
    }
    if(l == r) {
        while(cur < n && mark[cur]) ++cur;
        if(cur > upper) return;
        //cerr << "meow " << l << ' ' << cur << '\n';
        tr[p] = cur;
        mark[cur] = 1;
        tag[p] = 1;
        return;
    }
    int mid = l + r >> 1;
    if(mid >= qr) work(p << 1, l, mid, ql, qr);
    else if(mid < ql) work(p << 1 | 1, mid + 1, r, ql, qr);
    else work(p << 1, l, mid, ql, mid), work(p << 1 | 1, mid + 1, r, mid + 1, qr);
    up(p);
}
void fill(int l, int r, int vl, int vr) {
    if(l > r || vl > vr) return;
    //cerr << l << ' ' << r << ' ' << vl << ' ' << vr << '\n';
    cur = vl, upper = vr;
    work(1, 0, n - 1, l, r);
}

map<pii, int> mp;
int Query(int l, int r) {
    if(l == 0 && r == n - 1) return mp[pii(l, r)] = n;
    if(mp.find(pii(l, r)) == mp.end()) return mp[pii(l, r)] = query(l, r);
    return mp[pii(l, r)];
}

vector<int> perm(int n) {
    ::n = n, clear(mp);
    int pos = 0;
    vector<int> suf(n + 1), pre(n + 1);
    pre[n - 1] = n;
    dnw(i, n - 2, 0) {
        pre[i] = Query(0, i);
        if(pre[i] == 0) {
            pos = i + 1;
            break;
        }
    }
    vector<int> ans(n, -1);
    build(1, 0, n - 1);
    cur = 0;
    ans[pos] = 0;
    update(1, 0, n - 1, pos, 0);
    upw(i, pos + 1, n - 1) {
        if(pre[i] != pre[i - 1]) {
            ans[i] = pre[i - 1];
            update(1, 0, n - 1, i, ans[i]);
        }
    }
    int l = pos, lastmex = 1;
    int lasti = pos;
    upw(i, pos + 1, n - 1) {
        if(ans[i] != -1) {
            int mex = Query(l, i);
            //cerr << "du? " << l << ' ' << i << ' ' << mex << '\n';
            fill(l, i, lastmex + 1, mex - 1);
            lastmex = mex;
            if(mex == pre[i]) continue;
            int lastl = l;
            while(l > 0) {
                --l;
                mex = Query(l, i);
                //cerr << l << ' ' << i << ": " << mex << ' ' << lastmex << '\n';
                if(mex != lastmex) {
                    fill(l, i, lastmex, mex - 1);
                    lastmex = mex, lastl = l;
                }
                if(mex == pre[i]) {
                    //cerr << "du... " << l << ' ' << i << ": " << mex << ' ' << pre[i] << '\n';
                    break;
                }
            }
        }
    }
    cur = 0;
    work(1, 0, n - 1, 0, n - 1);

    vector<int> finalans;
    auto traverse = [&] (auto &&self, int p, int l, int r)->void {
        if(l == r) {
            finalans.push_back(tr[p]);
            return;
        }
        int mid = l + r >> 1;
        self(self, p << 1, l, mid), self(self, p << 1 | 1, mid + 1, r);
    };
    traverse(traverse, 1, 0, n - 1);
    //upw(i, 0, n - 1) cerr << finalans[i] << ' '; cerr << '\n';
    return finalans;
}


/*
void WaterM() {

}

signed main() {
    //freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
    signed _ = 1;
    //scanf("%d", &Type);
    //scanf("%d", &_);
    upw(round, 1, _) {
        WaterM();
    }
    return 0;
}
*/
