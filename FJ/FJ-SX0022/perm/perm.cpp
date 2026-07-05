#include "perm.h"
#include<bits/stdc++.h>

namespace xcy{
typedef int ll;
typedef std::pair<ll,ll> sp;
const int MAXN=30005;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define ppb pop_back
#define vc std::vector

ll a[MAXN],v[MAXN],vis[MAXN],p,i,j,k,l;
vc<sp>ls;

inline ll qry(ll L,ll R){return query(L-1,R-1);}
vc<ll> solve(ll n)
{
    for(p=1;p<n;++p){v[p]=qry(p+1,n);if(!v[p])break;}
    for(i=p+1;i<=n;++i)v[i]=qry(1,i-1);
    ls.clear();for(i=0;i<n;++i)vis[i]=0;
    for(v[p]=a[p]=0,i=p+1;i<=n;++i)
        if(i==n||v[i]!=v[i+1])a[i]=v[i],vis[a[i]]=1;
        else ls.emb(v[i],i);
    for(i=p-1;i;--i)
        if(i==n||v[i]!=v[i-1])a[i]=v[i],vis[a[i]]=1;
        else ls.emb(v[i],i);
    std::sort(ls.begin(),ls.end());
    for(i=n-1;i;--i)if(!vis[i])a[ls.back().se]=i,ls.ppb();
    vc<ll>ans;for(i=1;i<=n;++i)ans.emb(a[i]);
    return ans;
}

#undef fi
#undef se
#undef emp
#undef emb
#undef ppb
#undef vc
}
void init(int c,int t){return;}
std::vector<int> perm(int n){return xcy::solve(n);}