#include<bits/stdc++.h>
#include "perm.h"
#define DEBUG
#ifdef DEBUG
#define perr(...) fprintf(stderr,__VA_ARGS__)
#else
#define perr(...) void(0)
#endif
using namespace std;
typedef pair<int,int> pii;
void init(int c,int t){}
const int mn=30005;
int qry[mn];
vector<int>res;
vector<pii>l,r;
struct itv
{
    int l,r,id;
}a[mn];
bool cmp(itv x,itv y)
{
    return x.l<y.l;
}
set<pii>s;
vector<int> perm(int n)
{
    res.clear();
    l.clear();
    r.clear();
    res.resize(n);
    int zpos=0;
    for(int i=0;i<n;i++)
    {
        a[i].l=0;
        a[i].r=n-1;
        a[i].id=i;
    }
    for(int i=n-1;i>=0;i--)
    {
        if(i==n-1)qry[i]=n;
        else qry[i]=query(0,i);
        if(!qry[i])
        {
            res[i+1]=0;
            zpos=i+1;
            break;
        }
    }
    l.push_back({zpos,0});
    r.push_back({zpos,0});
    a[0].l=a[0].r=zpos;
    for(int i=zpos+1;i<n;i++)
    {
        if(qry[i]!=qry[i-1])
        {
            res[i]=qry[i-1];
            a[qry[i-1]].l=a[qry[i-1]].r=i;
            r.push_back({i,res[i]});
        }
        else
        {
            res[i]=0;
        }
    }
    qry[zpos]=query(zpos,n-1);
    for(int i=zpos-1;i>=0;i--)
    {
        if(i==0)qry[i]=n;
        else qry[i]=query(i,n-1);
        if(qry[i]!=qry[i+1])
        {
            res[i]=qry[i+1];
            a[qry[i+1]].l=a[qry[i+1]].r=i;
            l.push_back({i,res[i]});
        }
        else
        {
            res[i]=0;
        }
    }
    int lcur=1,rcur=1;
    int curmx=0;
    for(int i=1;i<=n;i++)
    {
        while(lcur<l.size() && l[lcur].second<=i)++lcur;
        while(rcur<r.size() && r[rcur].second<=i)++rcur;
        if(l[lcur-1].second==i || r[rcur-1].second==i)continue;
        a[i].l=l[lcur-1].first;
        a[i].r=r[rcur-1].first;
    }
    sort(a,a+n,cmp);
    int now=0;
    for(int i=0;i<n;i++)
    {
        while(now<n && a[now].l<=i)
        {
            s.insert({a[now].r,a[now].id});
            ++now;
        }
        assert(s.size());
        res[i]=(*s.begin()).second;
        s.erase(s.begin());
    }
    // printf("%d\n",s.size());
    return res;
}