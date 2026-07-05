#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
constexpr int N=3e4+5;
int fa[N];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
void merge(int x,int y)
{
    x=find(x);y=find(y);
    if(x==y) return;
    fa[x]=y;
}
void init(int c, int t)
{
    ;
}
std::vector<int> perm(int n)
{
    for(int i=0;i<=n;i++) fa[i]=i;
    vector<int> res(n),dir(n);
    int lst=n,l,r;
    vector<int> p,q;
    for(int i=n-2;;i--)
    {
        int tmp=query(0,i);
        if(tmp!=lst)
        {
            res[i+1]=tmp;merge(i+1,i+2);
            if(tmp==0){l=r=i+1;break;}
            dir[tmp]=1;p.emplace_back(tmp);
        }
        lst=tmp;
        if(i==0){res[0]=0;merge(0,1);l=r=0;break;}
    }
    lst=query(l,n-1);
    for(int i=l-1;i>=0;i--)
    {
        int tmp=i==0?n:query(i,n-1);
        if(tmp!=lst) res[i]=lst,merge(i,i+1),dir[lst]=-1,q.emplace_back(lst);
        lst=tmp;
    }
    reverse(q.begin(),q.end());
    // for(auto x:p) cout<<x<<' ';
    // cout<<endl;
    // for(auto x:q) cout<<x<<' ';
    // cout<<endl;
    int now=1;
    for(;l>0||r<n-1;)
    {
        int op=dir[now];
        if(op==1)
        {
            p.pop_back();
            for(r++;res[r]!=now;r++);
            res[r]=now;merge(r,r+1);
            int tmp;
            if(!p.size()&&!q.size()) tmp=n;
            else if(!q.size()) tmp=p.back();
            else if(!p.size()) tmp=q.back();
            else tmp=min(p.back(),q.back());
            for(int i=now+1,x=find(l);i<tmp;i++,x=find(x))
                res[x]=i,merge(x,x+1);
            now=tmp;
        }
        else
        {
            q.pop_back();
            for(l--;res[l]!=now;l--);
            res[l]=now;merge(l,l+1);
            int tmp;
            if(!p.size()&&!q.size()) tmp=n;
            else if(!q.size()) tmp=p.back();
            else if(!p.size()) tmp=q.back();
            else tmp=min(p.back(),q.back());
            for(int i=now+1,x=find(l);i<tmp;i++,x=find(x))
                res[x]=i,merge(x,x+1);
            now=tmp;
        }
    }
    // for(auto x:res) cout<<x<<' ';
    // cout<<endl;
    return res;
}