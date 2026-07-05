#include <bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
using namespace std;
const int N=100005;
int pre[N],suf[N],l[N],r[N];
vector<pii>vec[N];
set<pii>s;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    vector<int>ans(n);
    bool flg=0;
    s.clear();
    for(int i=0;i<n;i++) l[i]=-1,r[i]=-1,pre[i]=0,suf[i]=0,vec[i].clear();
    for(int i=0;i<n;i++)
    {
        if(flg)
        {
            int res=query(0,i-1);
            suf[i]=res;
            continue;
        }
        if(i==n-1) break;
        int res=query(i+1,n-1);
        if(res==0)
        {
            flg=1;
            continue;
        }
        pre[i]=res;
    }
    l[pre[0]]=0,r[pre[0]]=0;
    for(int i=1;i<n;i++)
    {
        if(pre[i]<pre[i-1]) l[pre[i]]=i,r[pre[i]]=i;
    }
    l[suf[n-1]]=n-1,r[suf[n-1]]=n-1;
    for(int i=n-2;i>=0;i--)
    {
        if(suf[i]<suf[i+1]) l[suf[i]]=i,r[suf[i]]=i;
    }
    int L=0,R=n-1;
    for(int i=n-1;i>=0;i--)
    {
        if(l[i]==-1)
        {
            while(pre[L]>i&&L<n-1) L++;
            while(suf[R]>i&&R>0) R--;
            l[i]=L,r[i]=R;
        }
        vec[l[i]].pb({i,r[i]});
    }
    for(int i=0;i<n;i++)
    {
        for(auto u:vec[i]) s.insert({u.se,u.fi});
        int p=(*s.begin()).se;
        ans[i]=p;
        s.erase(s.begin());
    }
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static && ./perm
/*
0 1
6
4 2 3 5 0 1
*/