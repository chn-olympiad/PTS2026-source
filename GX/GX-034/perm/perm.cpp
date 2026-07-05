#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[30005];
bool used[30005];
bool undef[300005];
int n,cc,tt;
void init(int c,int t) { cc=c,tt=t; }
std::vector<int> perm(int n)                                            
{
    memset(a,0,sizeof a);
    memset(used,0,sizeof used);
    memset(undef,0,sizeof undef);
    int l=0,r=n-1;
    int ans;
    while(l<=r)
    {
        ans=query(l+1,n-1);
        if(l==0||ans<a[l-1])
            a[l]=ans,used[ans]=1;
        else a[l]=a[l-1],undef[l]=1;
        l++;
        if(ans==0||l>=n-1) break;
    }
    while(l<=r)
    {
        ans=query(0,r-1);
        if(r==n-1||ans<a[r+1])
            a[r]=ans,used[ans]=1;
        else a[r]=a[r+1],undef[r]=1;
        r--;
        if(ans==0||r<=0) break;
    }
    int cur=0;
    for(int i=0;i<n;i++)
    {
        if(undef[i])
        {
            cur=a[i];
            while(used[cur]==1) cur++;
            a[i]=cur,used[cur]=1;
        }
    }
    std::vector <int> ret;
    for(int i=0;i<n;i++)
        ret.push_back(a[i]);
    return ret;
}
