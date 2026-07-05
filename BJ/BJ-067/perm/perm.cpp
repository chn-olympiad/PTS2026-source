#include "perm.h"
#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pow power
using namespace std;
void init(int c, int t){
    return;
}
map<pair<int,int>,int> mp;
int Query(int l,int r)
{
    if(mp.count(make_pair(l,r))) return mp[make_pair(l,r)];
    return mp[make_pair(l,r)]=query(l,r);
}
vector<int> fa;
int getfa(int x){if(x==fa[x]) return x;return fa[x]=getfa(fa[x]);}
std::vector<int> perm(int n){
    vector<int> ans(n,0);
    fa.clear();
    fa.resize(n);
    mp.clear();
    mp[make_pair(0,n-1)]=n;
    for(int i=0;i<n;i++) fa[i]=i;
    int l=0;
    int prv=n;
    while(l!=n-1)
    {
        int g=Query(l+1,n-1);
        if(!g) break;
        if(g!=prv)
        {
            ans[l]=g;
            fa[g]=g+1;
            prv=g;
        }
        ++l;
    }
    fa[0]=1;
    int r=n-1;
    prv=n;
    while(r>l)
    {
        int g=Query(0,r-1);
        if(g!=prv)
        {
            ans[r]=g;
            fa[g]=g+1;
            prv=g;
        }
        --r;
    }
    l=0;
    prv=n;
    while(l!=n-1)
    {
        int g=Query(l+1,n-1);
        if(!g) break;
        if(g!=prv) prv=g;
        else
        {
            ans[l]=getfa(prv);
            fa[ans[l]]=ans[l]+1;
        }
        ++l;
    }
    fa[0]=1;
    r=n-1;
    prv=n;
    while(r>l)
    {
        int g=Query(0,r-1);
        if(g!=prv) prv=g;
        else
        {
            ans[r]=getfa(prv);
            fa[ans[r]]=ans[r]+1;
        }
        --r;
    }
    // for(int i=0;i<n;i++) cout<<ans[i]<<' ';cout<<endl;
    return ans;
}
