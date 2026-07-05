#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=15;
#define int long long

bool vis[maxn];
int mex[maxn][maxn];
int a[maxn];
int C,T;
int nn;
int calc(int l,int r)
{
    for(int i=1;i<=nn;i++) vis[i]=0;
    for(int i=l;i<=r;i++) vis[a[i]]=1;
    for(int i=1;i<=nn;i++) if(vis[i]==0) return i;
}
bool judge()
{
    for(int i=1;i<=nn;i++)
    {
        for(int j=i;j<=nn;j++)
        {
            if(mex[i][j]!=calc(i,j)) return 0;
        }
    }
    return 1;
}
vector<int>perm(int n)
{
    nn=n;
    vector<int> ans;
    memset(a,sizeof a,0);
    memset(mex,sizeof mex,0);
        int id0=0,id1=0;
        for(int i=0;i<=n-1;i++)
        {
            for(int j=i;j<=n-1;j++)
            {
                mex[i+1][j+1]=query(i,j);
            }
        }
        for(int i=1;i<=n;i++)
        {
            if(mex[1][i]!=0)
            {
                id0=i;
                break;
            }
        }
        for(int i=1;i<=id0;i++)
        {
            if(mex[i][id0]!=1)
            {
                id1=i;
                break;
            }
        }
        if(id1==0)
        {
            for(int i=id0;i<=n;i++)
            {
                if(mex[id0][i]!=1)
                {
                    id1=i;
                    break;
                }
            }
        }
        for(int i=1;i<=n;i++) a[i]=i;
        do
        {
            if(a[id0]!=0||a[id1]!=1) continue;
            if(judge()) break;
        }while(next_permutation(a+1,a+n+1));
        for(int i=1;i<=n;i++) ans.push_back(a[i]);
    return ans;
}
void init(int c,int t)
{
    C=c,T=t;
    return ;
}
