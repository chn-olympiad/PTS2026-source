#include<cstdio>
#include<vector>
#include<utility>
#include<cstring>
#include<random>
#include<algorithm>
#include"perm.h"
# define pii pair <int,int>
# define F first
# define S second
using namespace std;
typedef unsigned long long ULL;
const int N=3e5+10;
const int M=9e6+10;

struct Hash
{
    int head[M],nex[M],val[M],c[M],idx,temp;
    ULL key[M];

    void add(ULL x,int y)
    {
        temp=x-((x>>23)<<23);
        key[++idx]=x;
        val[idx]=y;
        nex[idx]=head[temp];
        c[idx]=temp;
        head[temp]=idx;
    }

    int query(ULL x)
    {
        temp=x-((x>>23)<<23);
        for(int i=head[temp];i;i=nex[i])
        {
            if(key[i]==x) return val[i];
        }
        return -1;
    }

    void clean()
    {
        for(int i=0;i<=idx;i++) key[i]=val[i]=nex[i]=head[c[i]]=0;
        idx=0;
    }
}mp;
ULL h[N];
vector <int> ans;

void start()
{
    random_device r;
    mt19937 d(r());
    uniform_int_distribution <ULL> rnd(1,10000000000000000000ULL);
    for(int i=1;i<=30000;i++) h[i]=rnd(d);
}

void init(int abc,int t)
{
    start();
    return ;
}

vector <int> perm(int n)
{
    ans.resize(n);  mp.clean();
    for(int i=0;i<n;i++) ans[i]=-1;
    int l=0,r=n-1,mid,pos0,pos1,x,lever,it;
    
    while(l!=r)
    {
        mid=(l+r)>>1;
        it=mp.query(h[l]+h[mid]);
        if(it!=-1) x=it;
        else x=query(l,mid),mp.add(h[l]+h[mid],x);
        if(x) r=mid;
        else l=mid+1;
    }
    ans[pos0=pos1=l]=0;
    lever=1;
    
    while(lever!=n)
    {
        it=mp.query(h[pos0]+h[pos1]);
        if(it!=-1) x=it;
        else x=query(pos0,pos1),mp.add(h[pos0]+h[pos1],x);
        if(x!=lever)
        {
            for(int i=lever;i<x;i++)
                for(int j=pos0+1;j<pos1;j++)
                    if(ans[j]==-1)
                    {
                        ans[j]=i;
                        break;
                    }
            lever=x;
            continue;
        }
        it=mp.query(h[0]+h[pos1]);
        if(it!=-1) x=it;
        else x=query(0,pos1),mp.add(h[0]+h[pos1],x);
        if(x!=lever)
        {
            l=0,r=pos0-1;
            while(l!=r)
            {
                mid=(l+r+1)>>1;
                it=mp.query(h[mid]+h[pos1]);
                if(it!=-1) x=it;
                else x=query(mid,pos1),mp.add(h[mid]+h[pos1],x);
                if(x==lever) r=mid-1;
                else l=mid;
            }
            ans[pos0=l]=lever;
        }
        else
        {
            l=pos1+1,r=n-1;
            while(l!=r)
            {
                mid=(l+r)>>1;
                it=mp.query(h[pos0]+h[mid]);
                if(it!=-1) x=it;
                else x=query(pos0,mid),mp.add(h[pos0]+h[mid],x);
                if(x==lever) l=mid+1;
                else r=mid;
            }
            ans[pos1=l]=lever;
        }
        lever++;
    }
    return ans;
}