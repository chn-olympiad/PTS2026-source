#include "perm.h"
#include<iostream>
#include<algorithm>
#include<vector>
#include<set>
using namespace std;
typedef int ll;
typedef pair<ll,ll> pll;
void init(int c,int t){}
ll f[30005];
vector<int> a;
ll que(ll l,ll r)
{
    if(l>r)return 0;
    else return query(l,r);
}
vector<pll> tmp;
bool ok[30005];
vector<int> perm(int n)
{
    a.resize(n);
    ll pos=0;
    for(int i=0;i<n;i++)
    {
        f[i]=que(i+1,n-1);
        if(f[i]==0){pos=i;break;}
    }
    for(int i=pos+1;i<n;i++)
    {
        f[i]=que(0,i-1);
    }
    for(int i=0;i<n;i++)ok[i]=0;
    tmp.clear();
    a[pos]=0,ok[0]=1;
    for(int i=0;i<pos;i++)
    {
        if(i==0||f[i]!=f[i-1])a[i]=f[i],ok[f[i]]=1;
        else tmp.push_back({f[i],i});
    }
    for(int i=n-1;i>pos;i--)
    {
        if(i==n-1||f[i]!=f[i+1])a[i]=f[i],ok[f[i]]=1;
        else tmp.push_back({f[i],i});
    }
    sort(tmp.begin(),tmp.end());
    ll p=0;
    for(int i=0;i<n;i++)
    {
        if(!ok[i])a[tmp[p].second]=i,p++;
    }
    return a;
}