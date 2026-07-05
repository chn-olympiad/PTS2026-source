#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 3e4 + 12;
void init(int c, int t) {
    return;
}
int ans[MAXN],mn[MAXN],vis[MAXN],rem[MAXN],cnt;
inline int mq(int l,int r)
{
    if (l>r) return 0;
    return query(l-1,r-1);
}
int pe[MAXN];
bool cmp(int x,int y)
{
    return mn[x] > mn[y];
}
vector<int> perm(int n) {
    for (int i=0;i<=n+1;i++) ans[i] = -1,mn[i] = -1,vis[i] = 0;
    int p = -1;
    for (int i=1;i<=n;i++)
    {
        int cur = mq(i+1,n);
        mn[i] = cur;
        if (mn[i]!=mn[i-1]) ans[i] = mn[i];
        if (cur==0)
        {
            p = i;
            break;
        }
    }
    //cerr << p << endl;
    for (int i=n;i>p;i--)
    {
        int cur = mq(1,i-1);
        //cerr << cur << endl;
        mn[i] = cur;
        if (mn[i]!=mn[i+1]) ans[i] = mn[i];
    }
    for (int i=1;i<=n;i++)
        if (ans[i]!=-1) vis[ans[i]] = 1;
    cnt = 0;
    for (int i=0;i<n;i++)
        if (vis[i]==0) rem[++cnt] = i;
    for (int i=1;i<=n;i++) pe[i] = i;
    sort(pe+1,pe+n+1,cmp);
    for (int t=1;t<=n;t++)
    {
        int x = pe[t];
        if (ans[x]==-1) ans[x] = rem[cnt--];
    }
    vector<int> ret;
    for (int i=1;i<=n;i++)
    {
        ret.push_back(ans[i]);
    }
    return ret;
}
