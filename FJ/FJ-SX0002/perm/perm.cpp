#include "perm.h"
#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
const int N=40000;
int p[N],l[N],r[N];
bool vis[N];
vector<int>s,ans;
void init(int c, int t)
{

}
std::vector<int> perm(int n)
{
    int i,x,y,pos,pos1,pos2;
    for (i=0;i<n;i++) p[i]=-1;
    x=n;
    for (i=0;i<n-1;i++)
    {
        y=query(i+1,n-1);
        if (!y) break;
        if (x==y) continue;
        p[i]=y;
        x=y;
    }
    pos=i;
    p[pos]=0;
    x=n;
    for (i=n-1;i>pos;i--)
    {
        y=query(0,i-1);
        if (x==y) continue;
        p[i]=y;
        x=y;
    }
    for (i=0;i<n;i++) vis[i]=0;
    for (i=0;i<n;i++) if (p[i]>=0) vis[p[i]]=1;
    for (i=0;i<n;i++) l[i]=r[i]=pos;
    for (i=0;i<pos;i++) if (p[i]>=0) l[p[i]]=i;
    for (i=pos+1;i<n;i++) if (p[i]>=0) r[p[i]]=i;
    for (i=1;i<n;i++) l[i]=min(l[i],l[i-1]);
    for (i=1;i<n;i++) r[i]=max(r[i],r[i-1]);
    pos1=pos2=pos;
    s.clear();
    for (i=0;i<n;i++) if (!vis[i])
    {
        for (;pos1>l[i];pos1--) if (p[pos1-1]<0) s.push_back(pos1-1);
        for (;pos2<r[i];pos2++) if (p[pos2+1]<0) s.push_back(pos2+1);
        p[s.back()]=i;
        s.pop_back(); 
    }
    ans.clear();
    for (i=0;i<n;i++) ans.push_back(p[i]);
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static