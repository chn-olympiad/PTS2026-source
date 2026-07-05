#include "perm.h"
#include<bits/stdc++.h>
// #define int long long 
#define pii pair <int ,int >
const int N=3e4;
using namespace std;
int c,t,n,flag,lim,now,l,r;
int ans[N+5];
map <pii ,int > mp;
vector <int > las;
queue <int > res;
void init(int C, int T)
{
    c=C,t=T;
}
int ask(int l,int r) 
{
    if(mp.find({l,r})==mp.end()) return mp[{l,r}]=query(l-1,r-1);
    return mp[{l,r}];
}
void clear()
{
    map <pii ,int > {}.swap(mp);
    las.clear();
}
void go1()
{
    for(int i=r+1;i<=n;i++)
    {
        int u=ask(l,i);
        if(u!=now)
        {
            ans[i]=now;
            for(int i=now+1;i<u;i++)
            {
                int x=res.front();
                ans[x]=i;res.pop();
            }now=u;
        }
        else res.push(i);
        if(u==lim) {r=i;break;}
    }
}
void go2()
{
    for(int i=l-1;i>=1;i--)
    {
        int u=ask(i,r);
        if(u!=now)
        {
            ans[i]=now;
            for(int i=now+1;i<u;i++)
            {
                int x=res.front();
                ans[x]=i;res.pop();
            }now=u;
        }
        else res.push(i);
        if(u==lim) {l=i;break;}
    }
}
std::vector<int> perm(int N)
{
    n=N;
    if(c>=9&&c<=10) flag=1,l=r=1,lim=n;
    else 
    {
        int L=1,R=n;
        while(L<=R)
        {
            int mid=(L+R)/2,u=ask(1,mid);
            if(u) l=r=mid,lim=u,R=mid-1;
            else L=mid+1;
        }
        if(lim==1) flag=1,lim=ask(l,n);
        else flag=0;
    }now=1;ans[l]=0;
    while(l>1||r<n)
        if(flag==1) go1(),flag=0,lim=ask(1,r);
        else go2(),flag=1,lim=ask(l,n);
    clear();
    for(int i=1;i<=n;i++) las.push_back(ans[i]);
    return las;
}
