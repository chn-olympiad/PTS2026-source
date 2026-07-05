#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long lld;
#define fup(i, bg, ed) for(int i = (bg); i <= (ed); i++)
#define fdn(i, bg, ed) for(int i = (bg); i >= (ed); i--)
#define mms(f, x) memset(f, x, sizeof f)


const int N = 6e4+10;
int pre[N], suf[N];
int p[N];
bool vis[N];

int squery(int l, int r) {
    return query(l-1, r-1);
}

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    mms(pre, 0);
    mms(suf, 0);
    mms(p, -1);
    mms(vis, 0);
    // fup(i, 1, n) cerr << squery(1, i) << " \n"[i==n];
    // fup(i, 1, n) cerr << squery(i, n) << " \n"[i==n];
    // return vector<int>(n);
    int pos = 0;
    pre[n] = n;
    fdn(i, n-1, 1) {
        pre[i] = squery(1, i);
        if(!pre[i]) {
            pos = i;
            break;
        }
    }
    suf[1] = n;
    fup(i, 2, pos+1) suf[i] = squery(i, n);
    fdn(i, n-1, 1) if(!vis[pre[i]]) {
        p[i+1] = pre[i];
        vis[pre[i]] = 1;
    }
    fup(i, 2, n) if(!vis[suf[i]]) {
        p[i-1] = suf[i];
        vis[suf[i]] = 1;
    }
    int L, R;
    L = R = pos + 1;
    set<int> st;
    if(!~p[L]) st.insert(L);
    // fup(i, 0, n-1) cerr << pre[i] << "\t\n"[i==n-1];
    // fup(i, 2, n+1) cerr << suf[i] << "\t\n"[i==n+1];
    // fup(i, 1, n) cerr << p[i] << "\t\n"[i==n];
    fup(v, 0, n-1) if(!vis[v]) {
        while(pre[L] < v) {
            ++L;
            if(!~p[L]) st.insert(L);
        }
        while(suf[R] < v) {
            --R;
            if(!~p[R]) st.insert(R);
        }
        // cerr << L << " " << R << " " << v << "\n";
        // assert(st.size());
        int cur = *st.begin();
        st.erase(st.begin());
        p[cur] = v;
    }
    // iota(p.begin(), p.end(), 0);
    // fup(i, 1, n) cerr << p[i] << "\t\n"[i==n];
    return vector<int>(p + 1, p + n + 1);
    // query(0, 3);
    // query(3, 4);
    // query(1, 5);
    // query(3, 5);
    // return std::vector<int>{4, 2, 5, 3, 0, 1};
}
