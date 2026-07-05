#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int>p;
void init(int c, int t)
{
    return;
}
struct node{
    int l,r,l1,r1;
};
bool cmp(node x,node y)
{
    return x.l<y.l;
}
struct node2{
    int l,r,id;
};
vector<int>tree;
bool cmp2(node2 x,node2 y)
{
    return x.r-x.l<y.r-y.l;
}
int lson(int l,int r)
{
    return (l+r)/2;
}
int rson(int l,int r)
{
    return (l+r)/2+1;
}
void update(int x)
{
    tree[x]=max(tree[x*2],tree[x*2+1]);
    return;
}
void build(int l,int r,int x)
{
    if(l==r)
    {
        tree[x]=l-1;
        return;
    }
    build(l,lson(l,r),x*2);
    build(rson(l,r),r,x*2+1);
    update(x);
    return;
}
int get(int l,int r,int x,int l1,int r1)
{
    if(l>=l1&&r<=r1)
    return tree[x];
    int s=0;
    if(lson(l,r)>=l1)
    s=max(s,get(l,lson(l,r),x*2,l1,r1));
    if(rson(l,r)<=r1)
    s=max(s,get(rson(l,r),r,x*2+1,l1,r1));
    return s;
}
void change(int l,int r,int x,int to)
{
    if(l==r)
    {
        tree[x]=-1;
        return;
    }
    if(lson(l,r)>=to)
    change(l,lson(l,r),x*2,to);
    else
    change(rson(l,r),r,x*2+1,to);
    update(x);
    return;
}
std::vector<int> perm(int n)
{
    vector<int>us;
    us.resize(n+1);
    for(int i=0;i<us.size();i++)
    {
        us[i]=0;
    }
    int z=0;
    for(int i=n;i>=1;i--)
    {
        if(i==n)
        us[i]=n;
        else
        us[i]=query(0,i-1);
        if(us[i]==0)
        {
            z=i+1;
            break;
        }
    }
    vector<node>vec;
    int to=0;
    for(int i=z;i<=n;i++)
    {
        if(us[i]!=to)
        {
            vec.push_back(node{to,to,i,i});
            vec.push_back(node{0,us[i]-1,1,i});
            to=us[i];
        }
    }
    for(int i=z;i>=1;i--)
    {
        if(i==1)
        us[i]=n;
        else
        us[i]=query(i-1,n-1);
    }
    to=0;
    for(int i=z;i>=1;i--)
    {
        if(us[i]!=to)
        {
            vec.push_back(node{to,to,i,i});
            vec.push_back(node{0,us[i]-1,i,n});
            to=us[i];
        }
    }
    vec.push_back(node{0,n-1,1,n});
    priority_queue<p,vector<p>,less<p> >q1;
    priority_queue<p,vector<p>,greater<p> >q2;
    sort(vec.begin(),vec.end(),cmp);
    vector<int>lef,rig;
    lef.resize(n+1),rig.resize(n+1);
    z=0;
    for(int i=0;i<n;i++)
    {
        while(z<vec.size()&&vec[z].l==i)
        {
            q1.push(make_pair(vec[z].l1,vec[z].r));
            q2.push(make_pair(vec[z].r1,vec[z].r));
            z++;
        }
        while(!q1.empty()&&q1.top().second<i)
        q1.pop();
        while(!q2.empty()&&q2.top().second<i)
        q2.pop();
        lef[i]=q1.top().first;
        rig[i]=q2.top().first;
    }
    vector<node2>pl;
    for(int i=0;i<n;i++)
    {
        pl.push_back(node2{lef[i],rig[i],i});
    }
    sort(pl.begin(),pl.end(),cmp2);
    tree.resize(n*4+10);
    build(1,n,1);
    vector<int>uss;
    uss.resize(n);
    for(int i=0;i<n;i++)
    {
        int mx=get(1,n,1,pl[i].l,pl[i].r);
        change(1,n,1,mx+1);
        uss[mx]=pl[i].id;
    }
    return uss;
}