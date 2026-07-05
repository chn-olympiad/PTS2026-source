#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
struct node
{
    int l,r,num;
}a[30010];
void init(int c,int t)
{
    C=c;
    T=t;
    return;
}
int cmp(node x,node y)
{
    return x.r<y.r;
}
vector<int> perm(int n)
{
    int l=-1,r=-1,b[30010][2],ans[30010];
    for(int i=0;i<n;i++)
        b[i][0]=b[i][1]=ans[i]=-1;
    int ll=0,rr=n-1;
    while(ll<rr)
    {
        int tmp=query(ll,(ll+rr)/2);
        if(tmp!=0)
            rr=(ll+rr)/2;
        else
            ll=(ll+rr)/2+1;
    }
    b[0][0]=b[0][1]=ll;
    l=r=ll;
    for(int i=0;i<n;i++)
    {
        int tmp=query(l,r);
        if(tmp>i)
        {
            b[i][0]=l+1;
            b[i][1]=r-1;
            continue;
        }
        tmp=query(0,r);
        int tmp1=query(l,n-1);
        if(tmp>i)
        {
            ll=0,rr=l-1;
            while(ll<rr)
            {
                tmp=query((ll+rr)/2,r);
                if(tmp>i)
                    ll=(ll+rr)/2;
                else
                    rr=(ll+rr)/2-1;
                if(ll==rr-1)
                    break;
            }
            if(ll==rr-1)
            {
                tmp=query(rr,rr);
                if(tmp>i)
                    ll=rr;
                else
                    rr=ll;
            }
            b[i][0]=b[i][1]=ll;
        }
        if(tmp1>i)
        {
            ll=r+1,rr=n-1;
            while(ll<rr)
            {
                tmp=query(l,(ll+rr)/2);
                if(tmp>i)
                    rr=(ll+rr)/2;
                else
                    ll=(ll+rr)/2+1;
            }
            b[i][0]=b[i][1]=ll;
        }
    }
    vector<int> v;
    for(int i=0;i<n;i++)
    {
        a[i].num=i;
        a[i].l=b[i][0];
        a[i].r=b[i][1];
    }
    sort(a,a+n,cmp);
    for(int i=0;i<n;i++)
    {
        for(int j=a[i].l;j<=a[i].r;j++)
        {
            if(ans[j]==-1)
            {
                ans[j]=a[i].num;
                break;
            }
        }
    }
    for(int i=0;i<n;i++)
        v.push_back(ans[i]);
    return v;
}
