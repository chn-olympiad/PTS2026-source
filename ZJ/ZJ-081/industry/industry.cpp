#include <bits/stdc++.h>
using namespace std;

const int N=100005;
vector<int> G[N],S[N];
bool cmp(int u,int v)
{
    for(int i=0;i<min(S[u].size(),S[v].size());i++)
    {
        if(S[u][i]!=S[v][i])return S[u][i]>S[v][i];
    }
    return S[u].size()>S[v].size();
}
void dfs(int u,int fa)
{
    for(auto v:G[u])
    {
        if(v==fa)continue;
        dfs(v,u);
        for(auto x:S[v])S[u].push_back(x+1);
    }
    if(S[u].empty())S[u].push_back(0);
}
int a[N],b[N];
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c,n;
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    int m;
    cin>>m;
    while(m--)
    {
        int s,t,x,y,r;
        cin>>s>>t>>x>>y>>r;
        for(int i=1;i<=n;i++)S[i].clear();
        dfs(s,0);
        for(int i=1;i<=n;i++)sort(S[i].begin(),S[i].end(),greater<int>());
        for(int i=1;i<=n;i++)a[i]=i;
        sort(a+1,a+n+1,cmp);
        for(int i=1;i<=n;i++)
        {
            b[a[i]]=i;
            if(i>1&&!cmp(a[i],a[i-1])&&!cmp(a[i-1],a[i]))b[a[i]]=b[a[i-1]];
        }
        cout<<(b[t]<=r)<<'\n';
    }
    return 0;
}