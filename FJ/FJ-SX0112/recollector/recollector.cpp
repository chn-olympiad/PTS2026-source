#include<bits/stdc++.h>
#define N 5010
#define MOD 998244353
#define LL long long
using namespace std;

int C,T;

int n,hgt[N];
LL inv[N];
vector<pair<int,LL>>edge[N];

LL qpow(int a,int b)
{
    int res=1;
    while(b)
    {
        if(b&1) res=res*a%MOD;
        a=a*a%MOD;
        b>>=1;
    }
    return res;
}

void init(int u,int fa)
{

    hgt[u]=1;
    for(int i=0;i<edge[u].size();i++)
    {

        int v=edge[u];
        if(v==fa) continue;

    }
}

void aha()
{

    scanf("%d",&n);
    for(int i=1;i<=n-1;i++)
    {

        int u, v;
        scanf("%d%d",&u,&v);
        edge[u].push_back(make_pair(v,0LL));
        edge[v].push_back(make_pair(u,0LL));
    }



    return;
}


int main()
{
    for(int i=1;i<=5000;i++)
    {

        inv[i]=qpow(i,MOD-2);
    }

    scanf("%d%d",&C,&T);
    while(T--)
    {

        aha();
    }
    // I walking on the long street

    return 0;
}
