#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
vector<int> p;
int dy[30010];
queue<int> q;
void init(int c, int t){return;}
std::vector<int> perm(int n)
{
    p.clear();
    for(register int i=0;i<n;i++) p.push_back(0);
    for(register int i=0;i<n;i++) dy[i]=-1;
    while(!q.empty()) q.pop();
    int pos=n-1,la=n;
    for(register int i=1;i<n;i++)
    {
        int x=query(i,n-1);
        if(x!=la) p[i-1]=x,la=x,dy[x]=i-1;
        if(!x){pos=i-1;break;}
    }
    la=n;
    for(register int i=n-2;i>=pos;i--)
    {
        int x=query(0,i);
        if(x!=la) p[i+1]=x,la=x,dy[x]=i+1;
    }
    la=0;
    int l=dy[0],r=dy[0];
    for(register int i=1;i<n;i++)
    {
        if(dy[i]==-1) continue;
        for(register int j=la+1;j<i;j++) p[q.front()]=j,q.pop();
        if(dy[i]<l){for(register int j=dy[i]+1;j<l;j++) q.push(j);l=dy[i];}
        else{for(register int j=r+1;j<dy[i];j++) q.push(j);r=dy[i];}
        la=i;
    }
    for(register int j=la+1;j<n;j++) p[q.front()]=j,q.pop();
    return p;
}