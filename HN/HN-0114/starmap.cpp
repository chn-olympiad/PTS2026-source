#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
#define ll unsigned long long
int C,t;
void init(int _,int __){C=_,t=__;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    vector<ll> dp,tmp;
    map<ll,int> fa;
    ll a=0;
    for(int i=0;i<m;i++)
        u[i]--,v[i]--,
        a|=1<<u[i]*n+v[i],
        a|=1<<v[i]*n+u[i];
    dp.push_back(a);
    while(p--){
        for(ll i=0;i<(1<<n);i++)
            if(__builtin_popcountll(i)==k){
                for(auto j:dp){
                    ll tmp2=j;
                    for(int k=0;k<n;k++){
                        if(i&(1<<k))
                            j^=(i^(1<<k))<<n*k;
                    }
                    if(fa.find(j)==fa.end())
                        tmp.push_back(j),
                        fa[j]=i;
                }
            }
        for(auto i:tmp)dp.push_back(i);
        tmp.clear();
    }
    ll x=dp[0];
    for(auto i:dp)
        if(__builtin_popcountll(i)>__builtin_popcountll(x))
            x=i;
    report(__builtin_popcountll(x)/2);
    while(x!=a){
        ll tmp=fa[x];
        vector<int> b;
        for(int i=0;i<n;i++)
            if(tmp&(1<<i))
                x^=(tmp^(1<<i))<<n*i,b.push_back(i+1);
        invert(b);
    }
}
