#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;

void init(int c,int t){}

int pos,r,L,R;
int lft[N],rht[N];
int used[N];
queue<int> que;
vector<int> ans;
vector<int> perm(int n)
{
    ans.clear();
    ans.resize(n);
    for(int i=0;i<n;i++) lft[i]=rht[i]=used[i]=0;
    rht[0]=n;
    for(pos=1;pos<n;pos++)
    {
        rht[pos]=query(pos,n-1);
        if(!rht[pos]) break;
    }
    pos--;
    L=R=pos;
    lft[n-1]=n;
    ans[pos]=0;
    for(int i=pos;i<n-1;i++) lft[i]=query(0,i);
    for(int i=1;i<n;i++)
    {
        if(rht[L]<lft[R])
        {
            L--;
            if(rht[L]!=rht[L+1])
            {
                ans[L]=rht[L+1];
                used[rht[L+1]]=1;
            }
            else que.push(L);
        }
        else
        {
            R++;
            if(lft[R]!=lft[R-1])
            {
                ans[R]=lft[R-1];
                used[lft[R-1]]=1;
            }
            else que.push(R);
        }
    }
    for(int i=1;i<n;i++)if(!used[i])
    {
        ans[que.front()]=i;
        que.pop();
    }
    return ans;
}
