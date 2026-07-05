#include"perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t)
{}
int pre[30001],suf[30001],a[30001],l,r,h,vis[30001],v[30001];
vector<int>vec,ans;
vector<int>perm(int n)
{
    for(int i=0;i<n;i++)
        vis[i]=v[i]=0;
    for(int i=1;i<=n;i++)
        pre[i]=suf[i]=0;
    int zero=n;
    for(int i=1;i<n;i++)
    {
        pre[i]=query(i,n-1);
        if(!pre[i])
        {
            zero=i;
            break;
        }
    }
    for(int i=zero+1;i<=n;i++)
        suf[i]=query(0,i-2);
    v[1]=v[n]=1;
    for(int i=2;i<=zero;i++)
        if(pre[i]!=pre[i-1])
            v[i]=1;
    for(int i=n-1;i>=zero;i--)
        if(suf[i]!=suf[i+1])
            v[i]=1;
    for(int i=1;i<=n;i++)
        vis[pre[i]]=vis[suf[i]]=1;
    vec.clear();
    ans.clear();
    for(int i=0;i<n;i++)
        if(!vis[i])
            vec.push_back(i);
    h=0;
    a[zero]=0;
    l=zero-1;
    r=zero+1;
    while(l>=1||r<=n)
    {
        if(l>=1&&v[l])
        {
            a[l]=pre[l];
            --l;
            continue;
        }
        if(r<=n&&v[r])
        {
            a[r]=suf[r];
            ++r;
            continue;
        }
        if(l<1)
        {
            a[r]=vec[h++];
            ++r;
            continue;
        }
        if(r>n)
        {
            a[l]=vec[h++];
            --l;
            continue;
        }
        if(pre[l]<suf[r])
        {
            a[l]=vec[h++];
            --l;
            continue;
        }
        a[r]=vec[h++];
        ++r;
    }
    for(int i=1;i<=n;i++)
        ans.push_back(a[i]);
    return ans;
}