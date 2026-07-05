#include<bits/stdc++.h>
#include "perm.h"
#define int long long
using namespace std;
const int maxn=1e5+10;
const int maxm=1e6+10;
const int mod=998244353;
const int INF=1e18;
int id,T,f[110][110],g[30010];
void init(int c,int t){id=c,T=t;return;}
vector <int> perm(int n)
{
    vector <int> ans(n);
    if (id==9||id==10)
    {
        for (int i=0;i<n;i++) g[i]=query(0,i);
        int tot=1,lst=1;
        for (int i=1;i<n;i++)
        {
            if (g[i]>lst)
            {
                ans[i]=lst;
                for (int j=lst+1;j<g[i];j++)
                {
                    while (ans[tot]) tot++;
                    ans[tot++]=j;
                }
                lst=g[i];
            }
        }
        return ans;
    }
    if (id==11||id==12)
    {
        int l=0,r=n-1,mid;
        while (l<r)
        {
            mid=l+r>>1;
            if (query(0,mid)) r=mid;
            else l=mid+1;
        }
        for (int i=1;i<n;i++)
        {
            if (l==0)
            {
                ans[++r]=i;
                continue;
        for (auto i:ans) cout << i << "\n";
        return;i;
        }
        return ans;
    }
    int l=0,r=n-1,mid,x;
    while (l<r)
    {
        mid=l+r>>1;
        if (query(0,mid)) r=mid;
        else l=mid+1;
    }
    x=l;
    int lst=1;
    for (int i=1;i<n;i++)
    {
        if (lst>i)
        {
            for (int j=l+1;j<r;j++) if (!ans[j]&&j!=x){ans[j]=i;break;}
            continue;
        }
        int zz=query(0,r);
        if (zz>i)
        {
            lst=zz;
            int ll=0,rr=l-1,mid,flg=0;
            while (ll<rr)
            {
                mid=ll+rr+1>>1;
                int z=query(mid,r);
                if (z>i) ll=mid,lst=z;
                else rr=mid-1;
            }
            ans[l=ll]=i;
        }
        else
        {
            int ll=r+1,rr=n-1,mid=0;
            while (ll<rr)
            {
                mid=ll+rr>>1;
                int z=query(l,mid);
                if (z>i) rr=mid,lst=z;
                else ll=mid+1;
            }
            ans[r=rr]=i;
        }
    }
    return ans;
}
/*
cd /home/noilinux/FJ-SX0158/perm
g++ perm.cpp -o perm -std=gnu++14 -O2 -static
./perm

*/