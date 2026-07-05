#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int MAXN = 3e4 + 10;
int pre[MAXN], suf[MAXN];
int p[MAXN];
int ans[MAXN];
vector<int> perm(int n) {
    memset(pre, 0, sizeof pre);
    memset(suf, 0, sizeof suf);
    int st = 0;
    for(int i = 1; i < n; ++i) 
    {
        suf[i] = query(i, n - 1);
        if (!suf[i]) break;
        st = i;
    }
    for(int i = st; i < n - 1; ++i) 
    {
        pre[i] = query(0, i);
    }
    pre[n - 1] = suf[0] = n;
    memset(p, -1, sizeof p);
    for(int i = 0; i < n; ++i) if (pre[i] != pre[i - 1]) p[pre[i - 1]] = i;
    for(int i = 0; i < n; ++i) if (suf[i] != suf[i + 1]) p[suf[i + 1]] = i;
    int l = p[0], r = p[0];
    queue<int> q;
    for(int i = 0; i < n; ++i)
    {
        if (p[i] == -1)
        {
            ans[q.front()] = i;
            q.pop();
            continue;
        }
        ans[p[i]] = i;
        if (p[i] < l)
        {
            for(int j = p[i] + 1; j < l; ++j) q.push(j);
            l = p[i];
        }
        if (p[i] > r)
        {
            for(int j = r + 1; j < p[i]; ++j) q.push(j);
            r = p[i];
        }
    }
    vector<int> v(ans, ans + n);
    return vector<int>(ans, ans + n);
}
