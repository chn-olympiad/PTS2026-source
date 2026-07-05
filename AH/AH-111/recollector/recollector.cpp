#include<bits/stdc++.h>
#define float double
using namespace std;
const int N=5002;
float ans=0;
int n;
struct edge{
    int to,w;
};
int a[N],fa[N];
float l[N];
vector<edge> Q[N];
int solve1(int p)
{
    int i;
    if(Q[p].size()==1&&p!=1)
    {
        fa[p]=Q[p][0].to;
        a[p]=1;
        return 1;
    }
    for(i=0;i<Q[p].size();i++)
    {
        if(fa[Q[p][i].to]!=0)
            continue;
        fa[Q[p][i].to]=p;
        a[p]+=solve1(Q[p][i].to);
    }
    for(i=0;i<Q[p].size();i++)
        l[Q[p][i].w]=(float)(a[p]-a[Q[p][i].to])/(float)a[p];
    return a[p];
}
void solve2(int p,float w)
{
    if(p!=1)
        ans+=w;
    if(ans>=998244353)
        ans-=998244353;
    for(int i=0;i<Q[p].size();i++)
    {
        if(Q[p][i].to!=fa[p])
            solve2(Q[p][i].to,l[Q[p][i].w]+w);
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t,i,j,u,v;
    cin>>c>>t;
    while(t--)
    {
        ans=0;
        cin>>n;
        fa[1]=1;
        for(i=1;i<=n-1;i++)
        {
            cin>>u>>v;
            Q[u].push_back({v,i});
            Q[v].push_back({u,i});
        }
        solve1(1);
        solve2(1,0);
        cout<<int((ans-floor(ans))*998244353)<<"\n";
        for(i=1;i<=n-1;i++)
        {
            a[i]=0;
            l[i]=0;
            Q[i].clear();
        }
        Q[n].clear();
    }
    return 0;
}
