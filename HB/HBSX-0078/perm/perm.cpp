#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int C,T,N,target;
void init(int c, int t) {
    C=c,T=t;
    target=0;
    return;
}

typedef array<int,2> gap;
static gap intersect(gap x,gap y)
{
    return {max(x[0],y[0]),min(x[1],y[1])};
}

gap place[30005];

static int optimized_query(int l,int r)
{
    int k=query(l,r);
    for(int i=target;i<k;i++)
        place[i]=intersect(place[i],{l,r});
    return k;
}

static int bisearch(int ql,int qr,int fix,int dir)
{
    place[target]=intersect(place[target],{ql,qr});
    int l=place[target][0],r=place[target][1],ans=(dir==0?0:N-1);
    if(l==r)
        return l;
    if(dir==0)
    {
        while(l<=r)
        {
            l=max(l,place[target][0]);
            r=min(r,place[target][1]);
            if(l>r) return ans;
            int mid=(l+r)>>1;
            if(optimized_query(mid,fix)>target)
                ans=mid,l=mid+1;
            else
                r=mid-1;
        }
        return ans;
    }
    else
    {
        while(l<=r)
        {
            l=max(l,place[target][0]);
            r=min(r,place[target][1]);
            if(l>r) return ans;
            int mid=(l+r)>>1;
            if(optimized_query(fix,mid)>target)
                ans=mid,r=mid-1;
            else
                l=mid+1;
        }
        return ans;
    }
}

int fa[30005];
int find(int x)
{
    return x==fa[x]?x:fa[x]=find(fa[x]);
}

std::vector<int> perm(int n) {
    std::vector<int> res(n);
    N=n;
    for(int i=0;i<n;i++)
        place[i]={0,n-1};
    iota(fa,fa+n+1,0);
    int subl,subr;
    target=0;
    subl=subr=bisearch(0,n-1,0,1);
    res[subl]=0;
    fa[subl]=find(subl+1);
    target=1;
    while(target<n)
    {
        int newtarget=optimized_query(subl,subr);
        int pos=subl;
        for(int i=target;i<newtarget;i++)
        {
            pos=find(pos);
            res[pos]=i;
            fa[pos]=find(pos+1);
        }
        if(newtarget==n) break;
        target=newtarget;
        if(place[newtarget][1]<subl || optimized_query(0,subr)>newtarget)
        {
            subl=bisearch(0,subl-1,subr,0);
            fa[subl]=find(subl+1);
            res[subl]=newtarget;
        }
        else
        {
            subr=bisearch(subr+1,n-1,subl,1);
            fa[subr]=find(subr+1);
            res[subr]=newtarget;
        }
        target++;
        // cerr<<target<<'\n';
        // for(auto i:res)
        //     cout<<i<<' ';
        // cout<<'\n';
        // for(int i=0;i<n;i++)
        //     cout<<place[i][0]<<' '<<place[i][1]<<'\n';
    }
    return res;
}
