#include "perm.h"
#include<set>
#include<iostream>
#include<vector>
#include<cassert>
#include<algorithm>
using namespace std;
void init(int c,int t)
{
    ;
}
const int nr=3e4+10;
struct node{
    int id,x;
}a[nr];
int cur;
bool cmp(node x,node y)
{
    return x.x>y.x;
}
std::vector<int>perm(int n)
{
    vector<int>ans,type;
    for(int i=0;i<n;i++)ans.push_back(0),type.push_back(0);
    ans[0]=query(1,n-1),ans[n-1]=query(0,n-2);
    type[0]=type[n-1]=1;
    int nowl=0,nowr=n-1,nmex;
    if(ans[0]>ans[n-1])nowl=1,nmex=ans[0];
    else nowr=n-2,nmex=ans[n-1];
    while(nowl<nowr)
    {
        if(type[nowl])
        {
            int x=query(nowl,nowr-1);
            if(x==nmex)type[nowr]=2;
            else type[nowr]=1;
            ans[nowr]=x;
        }
        else
        {
            int x=query(nowl+1,nowr);
            if(x==nmex)type[nowl]=2;
            else type[nowl]=1;
            ans[nowl]=x;
        }
        if(ans[nowl]<ans[nowr])nmex=ans[nowr],nowr--;
        else nmex=ans[nowl],nowl++;
    }
    set<int>s;
    for(int i=0;i<n;i++)s.insert(i);
    cur=0;
    for(int i=0;i<n;i++)
        if(type[i]==1)
        {
            s.erase(s.find(ans[i]));
        }
        else a[++cur]={i,ans[i]};
    sort(a+1,a+cur+1,cmp);
    for(int i=1;i<=cur;i++)
    {
        ans[a[i].id]=*prev(s.end());
        s.erase(prev(s.end()));
    }
    return ans;
}
