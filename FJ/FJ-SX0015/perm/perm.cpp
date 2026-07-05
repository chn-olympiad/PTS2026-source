#include "perm.h"
#include<bits/stdc++.h>
#define rep(i, s, t) for(int i = (s); i <= (t); i ++)
#define per(i, s, t) for(int i = (s); i >= (t); i --)
using namespace std;
template<typename T> void chmin(T& x, T y) { x = min(x, y); }
template<typename T> void chmax(T& x, T y) { x = max(x, y); }

void init(int c, int t) 
{
    return;
}

const int N = 3e4 + 5;
int suf[N], pre[N], a[N], pl[N], pr[N], pos[N];

vector<int> perm(int n)
{
    rep(i, 0, n - 1) a[i] = -1, pos[i] = -1;

    suf[0] = pre[n - 1] = n;
    int r = 1;
    while(r < n && (suf[r] = query(r, n - 1))) r ++;
    r --;
    rep(i, r, n - 2) pre[i] = query(0, i);
    
    a[r] = 0, pos[0] = r;
    rep(i, r + 1, n - 1) if(pre[i] != pre[i - 1]) a[i] = pre[i - 1], pos[a[i]] = i;
    per(i, r - 1, 0) if(suf[i] != suf[i + 1]) a[i] = suf[i + 1], pos[a[i]] = i;
    
    pl[0] = pr[0] = pos[0];
    rep(i, 1, n - 1) pl[i] = pos[i] != -1 ? min(pl[i - 1], pos[i]) : pl[i - 1];
    rep(i, 1, n - 1) pr[i] = pos[i] != -1 ? max(pr[i - 1], pos[i]) : pr[i - 1];

    int L = r, R = r;
    queue<int> qp;
    rep(i, 0, n - 1)
    {
        // cerr << i << " " << pl[i] << " " << pr[i] << endl;
        if(pos[i] != -1) continue;
        while(L > pl[i]) if(a[--L] == -1) qp.push(L);
        while(R < pr[i]) if(a[++R] == -1) qp.push(R);
        a[qp.front()] = i; qp.pop();
    }

    return vector<int>(a, a + n);
}
