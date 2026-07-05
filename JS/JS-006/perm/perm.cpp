#include <bits/stdc++.h>
#include "perm.h"
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
const ll mod1=998244353;
const ll mod2=1000000007;
using namespace std;
void init(int c, int t) {
    return;
}
int query(int l, int r);
int p[30004],q[30004];
int L[30004],R[30004];
vector<int> ans;
vector<int> idx;
std::vector<int> perm(int n)
{
    ans.clear();
    p[0]=n;
    int cur=0;
    while(1)
    {
        ++cur;
        if(cur==n) p[cur]=0;
        else p[cur]=query(cur,n-1);
        if(p[cur]==0)
        {
            for(int i=cur+1;i<=n;++i) p[i]=0;
            break;
        }
    }
    q[n+1]=n;
    for(int i=1;i<=cur;++i) q[i]=0;
    for(int i=n;i>cur;--i)
    {
        if(i==1) q[i]=0;
        else q[i]=query(0,i-2);
    }
    cur=0;
    for(int i=n-1;i>=0;--i)
    {
        while(p[cur]>i) ++cur;
        L[i]=cur-1;
    }
    cur=n+1;
    for(int i=n-1;i>=0;--i)
    {
        while(q[cur]>i) --cur;
        R[i]=cur-1;
    }
    ans.clear();ans=vector<int>(n,0);
    idx.clear();
    rep1(i,n-1)
    {
        if(L[i]==L[i-1]&&R[i]==R[i-1])
        {
            ans[idx.back()]=i;idx.pop_back();
        }
        else if(L[i]!=L[i-1])
        {
            ans[L[i]]=i;for(int j=L[i]+1;j<L[i-1];++j) idx.pb(j);
        }
        else
        {
            ans[R[i]]=i;for(int j=R[i-1]+1;j<R[i];++j) idx.pb(j);
        }
    }
    return ans;
}
// ikiro