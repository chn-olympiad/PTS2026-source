#include "perm.h"
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>

const int N=5e4+10;

void init(int c,int t)
{
    return;
}

int search(int l,int r,int x)
{
    const int LEFT=l;

    while(l<r)
    {
        int mid=(l+r)>>1;

        if(query(LEFT,mid)>x)
            r=mid;
        else l=mid+1;
    }

    return l;
}

int search_rev(int l,int r,int x)
{
    const int RIGHT=r;

    while(l<r)
    {
        int mid=(l+r+1)>>1;

        if(query(mid,RIGHT)>x)
            l=mid;
        else r=mid-1;
    }

    return l;
}

std::vector<int> ans;

struct Link{
    int pre,nxt;
}A[N];

void del(int x)
{
    A[A[x].pre].nxt=A[x].nxt;
    A[A[x].nxt].pre=A[x].pre;
    A[x].pre=A[x].nxt=-1;
}

std::vector<int> perm(int n)
{
    ans.clear();
    ans.resize(n);

    for(int i=0;i<n;i++)
        ans[i]=-1;

    for(int i=0;i<n;i++)
    {
        A[i].pre=i-1;
        A[i].nxt=i+1;

        if(i==0)
            A[i].pre=-1;
        if(i==n-1)
            A[i].nxt=-1;
    }

    int pos0=search(0,n-1,0),L=pos0,R=pos0,mex=1,last=0;

    ans[pos0]=0,del(pos0);

    while(R-L+1<n)
    {
        last=mex;

        if(query(L,n-1)>mex)//mex is on the right side
        {
            int p=search(L,n-1,mex);
            mex=query(L,p),R=p;

            int now=p,id=last;

            while(now!=-1&&now>L&&id<mex)
            {
                int pre=A[now].pre;

                ans[now]=id,++id;

                del(now);
                now=pre;
            }
        }
        else//mex on left
        {
            int p=search_rev(0,R,mex);
            mex=query(p,R),L=p;

            int now=p,id=last;

            while(now!=-1&&now<R&&id<mex)
            {
                int nxt=A[now].nxt;

                ans[now]=id,++id;

                del(now);
                now=nxt;
            }
        }
    }

    return ans;
}

