#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define mid ((l+r)/2)
#define rmid ((l+r+1)/2)
struct xy
{
    int d,l,r,id;//d:ding l,r:not sure,l~r.
}a[30100],c[30100];
bool b[30100];
map<pair<int,int>,int> mp;
inline int q(int l,int r)
{
    if(mp[{l,r}]!=0)return mp[{l,r}];
    else return mp[{l,r}]=query(l,r);
}
void init(int c,int t)
{
    return;
}
inline int findl(int l,int r,int k,int d)
{
    while(l<r)
    {
        if(q(rmid,d)>k)l=rmid;
        else r=rmid-1;
    }
    return l;
}
int findr(int l,int r,int k,int d)
{
    while(l<r)
    {
        if(q(d,mid)>k)r=mid;
        else l=mid+1;
    }
    return l;
}
inline bool cmp(xy x,xy y)
{
    if(x.r==y.r)return x.l<y.l;
    else return x.r<y.r;
}
std::vector<int> perm(int n)
{
    mp.clear();
    for(int i=0;i<n;++i)a[i]=(xy){-1,0,0,i},b[i]=0;
    //first:find 0
    int l=0,r=n-1,zero=-1,un=1;
    while(l<r)
    {
        if(q(l,mid)>0)r=mid;
        else l=mid+1;
    }
    zero=l;
    b[0]=1;
    a[0].d=zero;
    //second:find every num
    l=r=zero;
    //printf("%lld\n",zero);
    while(l!=0||r!=n-1)
    {
        //while(un<=n&&b[un]==1)un++;
        if(l!=0&&q(0,r)>un)
        {
            int t=findl(0,l-1,un,r);
            //printf("1:%lld %lld\n",un,t);
            l=t;
            a[un].d=t;
            b[un]=1;
            un++;
            for(;un<q(l,r);++un)
            {
                a[un].l=l;
                a[un].r=r;
                b[un]=1;
            }
        }
        else
        {
            int t=findr(r+1,n-1,un,l);
            //printf("2:%lld %lld\n",un,t);
            r=t;
            a[un].d=t;
            b[un]=1;
            un++;
            for(;un<q(l,r);++un)
            {
                a[un].l=l;
                a[un].r=r;
                b[un]=1;
            }
        }
        //printf("%lld %lld %lld\n",l,r,un);
    }
    int ans[n+2]={};
    int len=0;
    for(int i=0;i<n;++i)
    {
        //printf("%lld %lld %lld %lld\n",i,a[i].d,a[i].l,a[i].r);
        if(a[i].d!=-1)ans[a[i].d]=i;
        else c[++len]=a[i];
    }
    sort(c+1,c+1+len,cmp);
    int j=0,i=1;
    queue<xy> q;
    while(!q.empty())q.pop();
    while(i<=len)
    {
        while((ans[j]!=0||j==zero)&&j<n)j++;
        while((!q.empty())&&q.front().l<=j&&q.front().r>=j)
        {
            ans[j]=q.front().id;
            j++;q.pop();
            while((ans[j]!=0||j==zero)&&j<n)j++;
        }
        while(i<=len&&(!(c[i].l<=j&&c[i].r>=j)))q.push(c[i]),i++;
        ans[j]=c[i].id;i++;
    }
    vector<int> res;
    for(int i=0;i<n;++i)res.push_back(ans[i]);
    //puts("");
    return res;
}
/*
#include<bits/stdc++.h>
using namespace std;
#define int long long
int f[30100];
inline int findd(int k)
{
    if(k==f[k])return k;
    else return f[k]=findd(f[k]);
}
signed main()
{
    srand(19260817);
    srand(rand());
    freopen("1.in","w",stdout);
    int n=1000;
    printf("0 100\n");
    for(int qq=1;qq<=100;++qq)
    {
        for(int i=0;i<=1001;++i)f[i]=i;
        printf("1000\n");
        for(int i=1;i<=1000;++i)
        {
        int t=1000;
        while(t==1000)
        {
            t=rand()%1000;
            t=findd(t);
        }
        printf("%lld ",t);
        f[t]=t+1;
        }
    }
    return 0;
}
*/
