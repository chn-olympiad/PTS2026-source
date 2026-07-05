#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
map<pair<int,int>,int> p; 
int pos[30005];
int a[30005];
void init(int c, int t)
{
    return;
}
int ll,rr;
int now;
int querys(int l,int r)
{
    if(l==r&&a[l]!=-1)
    {
        if(a[l]==0) return 1;
        return 0;
    }
    if(p.find({l,r})!=p.end())
    {
        return p[{l,r}];
    }
    return p[{l,r}]=query(l,r);
}
int findx(int x,int n)
{
    if(x==0)
    {
        int l=0,r=n-1;
        while(l<=r)
        {
            int mid=(l+r)/2;
            int mex=querys(l,mid);
            if(mex>0)
            {
                pos[x]=mid;
                r=mid-1;
            }
            else
            {
                l=mid+1;
            }
        }
        ll=pos[0];
        rr=pos[0];
    }
    else
    {
        int mex1=querys(0,rr),mex2;
        if(now!=0) mex2=now;
        else mex2=querys(ll,rr);
        now=mex2;
        if(mex2>x)
        {
            int cnt=ll+1;
            for(int i=x;i<mex2;i++)
            {
                while(a[cnt]!=-1)
                {
                    cnt++;
                }
                a[cnt]=i;
                pos[i]=cnt;
            }
            return mex2;
        }
        else if(mex1>x)
        {
            int l=0,r=ll-1;
            while(l<=r)
            {
                int mid=(l+r)/2;
                int mex=querys(mid,rr);
                if(mex>x)
                {
                    pos[x]=mid;
                    l=mid+1;
                }
                else
                {
                    r=mid-1;
                }
            }
        }
        else
        {
            int l=rr+1,r=n-1;
            while(l<=r)
            {
                int mid=(l+r)/2;
                int mex=querys(ll,mid);
                if(mex>x)
                {
                    pos[x]=mid;
                    r=mid-1;
                }
                else
                {
                    l=mid+1;
                }
            }
        }
        if(pos[x]<ll)
        {
            ll=pos[x];
            now=0;
        }
        if(pos[x]>rr)
        {
            rr=pos[x];
            now=0;
        }
    }
    a[pos[x]]=x;
    return x+1;
}
vector<int> perm(int n)
{
    fill(a,a+n,-1);
    p.clear();
    now=0;
    vector<int> ans;
    int i=0;
    while(i<n)
    {
        i=findx(i,n);
    }
    for(i=0;i<n;i++)
    {
        // cout<<i<<" pos: "<<pos[i]<<'\n';
        ans.push_back(a[i]);
    }
    // for(i=0;i<n;i++) cout<<a[i]<<" ";
    // cout<<endl;
    return ans;
}