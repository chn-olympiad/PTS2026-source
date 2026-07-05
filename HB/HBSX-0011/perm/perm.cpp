#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int l[30001],r[30001];
void init(int c,int t)
{
    return;
}

void del(int x)
{
    if(l[x]!=-1)r[l[x]]=r[x];
    if(r[x]!=-1)l[r[x]]=l[x];
}

vector<int>perm(int n)
{
    vector<int>ou;
    vector<pair<int,int> >p[30001];
    for(int i=0;i<n;i++)l[i]=i-1,r[i]=i+1;
    r[n-1]=-1;
    ou.resize(n);
    int lx=0,rx=n-1,ans=-1;
    while(lx<=rx)
        {
        int mid=(lx+rx)>>1;
        if(query(0,mid)>0)ans=mid,rx=mid-1;
        else lx=mid+1;
        }
    p[1].push_back({ans,ans});
    for(int i=1;i<=n;i++)
        {
        sort(p[i].begin(),p[i].end());
        vector<pair<int,int> >q;
        int mi=1e9;
        for(int j=(int)p[i].size()-1;j>=0;j--)
            if(mi>p[i][j].second&&(j==0||p[i][j-1].first!=p[i][j].first))q.push_back(p[i][j]),mi=p[i][j].second;
        p[i]=q;
        for(int j=0;j<(int)p[i].size();j++)
            {
            int lx=p[i][j].first,rx=p[i][j].second,l=rx+1,r=n-1,ans=-1;
            if(query(lx,n-1)!=i)
                {
                while(l<=r)
                    {
                    int mid=(l+r)>>1;
                    if(query(lx,mid)!=i)ans=mid,r=mid-1;
                    else l=mid+1;
                    }
                if(ans!=-1)p[query(lx,ans)].push_back({lx,ans});
                }
            l=0,r=lx-1,ans=-1;
            if(query(0,rx)!=i)
                {
                while(l<=r)
                    {
                    int mid=(l+r)>>1;
                    if(query(mid,rx)!=i)ans=mid,l=mid+1;
                    else r=mid-1;
                    }
                if(ans!=-1)p[query(ans,rx)].push_back({ans,rx});
                }
            }
        }
    int nl=p[1][0].first,nr=p[1][0].second,now=0;
    ou[nl]=now,del(nl),now++;
    for(int i=2;i<=n;i++)
        {
        if(p[i].size()==0)continue;
        if(p[i][0].first<nl)
            {
            int x=p[i][0].first;
            while(now<i)ou[x]=now,now++,del(x),x=r[x];
            nl=p[i][0].first;
            }
        if(p[i][0].second>nr)
            {
            int x=p[i][0].second;
            while(now<i)ou[x]=now,now++,del(x),x=l[x];
            nr=p[i][0].second;
            }
        }
    return ou;
}
