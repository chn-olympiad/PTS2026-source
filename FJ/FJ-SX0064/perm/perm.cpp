#include<bits/stdc++.h>
#include "perm.h"
#define N 30006
using namespace std;
int lb[N],rb[N];
map<pair<int,int>,int> mp;
void init(int c,int t) {}
int qry(int l,int r)
{
    if(mp[{l,r}])return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
vector<int> perm(int n)
{
    mp.clear();
    vector<int> ans(n);
    for(int i=0;i<n;i++)ans[i]=-1;
    int l=0,r=n-1;
    for(int i=n;i;i--)
    {
        while(l<r&&qry(l,r-1)>=i)r--;
        while(l<r&&qry(l+1,r)>=i)l++;
        lb[i]=l,rb[i]=r;
    } ans[l]=0;
    for(int i=n;i>1;)
    {
        int j=i-1;
        while(lb[j]==lb[i]&&rb[j]==rb[i])j--;
        if(lb[i]<lb[j])ans[lb[i]]=j;
        if(rb[i]>rb[j])ans[rb[i]]=j;
        i=j;
    }
    for(int i=2;i<=n;i++)
    {
        if(lb[i]==lb[i+1]&&rb[i]==rb[i+1])continue;
        int j=i-1;
        while(lb[j]==lb[i]&&rb[j]==rb[i])j--;
        if(lb[i]<lb[j])
        {
            int now=lb[i];
            for(int k=i-1;k>j;k--)
            {
                while(ans[now]!=-1)now++;
                ans[now]=k;
            }
        }
        if(rb[i]>rb[j])
        {
            int now=rb[i];
            for(int k=i-1;k>j;k--)
            {
                while(ans[now]!=-1)now--;
                ans[now]=k;
            }
        }
    }
    return ans;
}
