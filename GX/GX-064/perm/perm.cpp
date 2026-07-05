#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
vector<int> q;
bool record[300005];
int num,couple;
void init(int c, int t) {
    num=c;couple=t;
    return;
}
int dfs(int l,int r)
{
    int p=query(l,r);
    if(p==0)    return 0;
    if(l==r)
    {
        record[0]=1;
        q[l]=0;
        return 1;
    }
    int mid=(l+r)>>1;
    int ans1=dfs(l,mid);
    int ans2=dfs(mid+1,r);
    if(ans1==0)
    {
        if(p>ans2)
        {
            q[mid]=ans2;
            record[ans2]=1;

        }
        int number=p-1;
        for(int i=r;i>=l;--i)
        {
            if(record[number])  break;
            if(q[i]==-1)
            {
                q[i]=number;
                record[number]=1;
                number--;
            }
        }
    }
    else
    {
        if(p>ans1)
        {
            q[mid+1]=ans1;
            record[ans1]=1;

        }
        int number=p-1;
        for(int i=l;i<=r;++i)
        {
            if(record[number])  break;
            if(q[i]==-1)
            {
                q[i]=number;
                record[number]=1;
                number--;
            }
        }
    }
    return p;
}
std::vector<int> perm(int n) {
    for(int i=0;i<n;++i)
    {
        record[i]=0;
        q[i]=-1;
    }
    dfs(0,n-1);
    int number=n-1;
    for(int i=0;i<=n-1;++i)
    {
        if(record[number])  break;
        if(q[i]==-1)
        {
            q[i]=number;
            record[number]=1;
            number--;
        }
    }
    return q;
}
