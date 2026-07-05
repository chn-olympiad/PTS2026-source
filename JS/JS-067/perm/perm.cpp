#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return;
}
bool f[30009];
priority_queue<pair<int,int> > pq;
vector<int> ret;
std::vector<int> perm(int n)
{
    ret.clear();
    for(int i=0;i<n;i++)
    {
        ret.push_back(0);
        f[i]=0;
    }
    int p,num,las=n-1;
    for(p=0;p+1<n;p++)
    {
        num=query(p+1,n-1);
        if(num<las)
        {
            ret[p]=num;
            f[num]=1;
            if(num==0)break;
        }
        else
        {
            pq.push({num,p});
        }
        las=num;
    }
    las=n-1;
    for(int i=n-1;i>p;i--)
    {
        num=query(0,i-1);
        if(num<las)
        {
            ret[i]=num;
            f[num]=1;
        }
        else
        {
            pq.push({num,i});
        }
        las=num;
    }

    for(int i=n-1;i>=0;i--)
    {
        if(f[i])continue;
        ret[pq.top().second]=i;
        pq.pop();
    }
    return ret;
}
