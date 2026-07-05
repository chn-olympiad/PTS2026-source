#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define mp make_pair
#define ll long long
#define pii pr<string,int>
#define piii pr<int,pii>
using namespace std;
vector<int> e[100005];
int n;
int dp[100005];
int fa[17][100005];
int lca(int x,int y)
{
    if(dp[x]>dp[y]) swap(x,y);
    for(int i=16;i>=0;i--) if(dp[y]-dp[x]>=1<<i) y=fa[i][y];
    if(x==y) return x;
    for(int i=16;i>=0;i--) if(fa[i][x]!=fa[i][y]) x=fa[i][x],y=fa[i][y];
    return fa[0][x];
}
void df1(int x,int p=0,int d=0)
{
    fa[0][x]=p;
    dp[x]=d;
    for(int t:e[x]) if(t!=p) df1(t,x,d+1);
}
void sA()
{
    df1(0);
    for(int i=1;i<17;i++) for(int j=0;j<n;j++) fa[i][j]=fa[i-1][fa[i-1][j]];
    int m;
    cin>>m;
    int x,y,ox,oy,r;
    while(m--)
    {
        cin>>x>>y>>ox>>oy>>r;
        x--;
        y--;
        if(ox&&oy)
        {
            int g=lca(x,y);
            cout<<dp[x]+dp[y]-dp[g]*2+1<<'\n';
        }
        else cout<<(ox||oy||x==y)<<'\n';
    }
    exit(0);
}
int a[2003][2003];
string s[2003],ls[2003];
pii p[2003];
void dfs(int x,int p=-1)
{
    for(int t:e[x]) if(t!=p) dfs(t,x);
    int z=0;
    for(int t:e[x]) if(t!=p) ls[z++]=s[t];
    sort(ls,ls+z);
    s[x]="(";
    for(int i=0;i<z;i++) s[x].append(ls[i]);
    s[x].push_back(')');
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios_base::sync_with_stdio(0);
    int c;
    cin>>c>>n;
    int u,v;
    for(int i=1;i<n;i++)
    {
        cin>>u>>v;
        u--;
        v--;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(c==2) sA();
    if(c<5||c>8) return 0;
    for(int i=0;i<n;i++)
    {
        dfs(i);
        for(int j=0;j<n;j++) p[j]=mp(s[j],j);
        sort(p,p+n);
        for(int j=0;j<n;j++)
        {
            if(j==0||p[j].f!=p[j-1].f) a[i][p[j].s]=j+1;
            else a[i][p[j].s]=a[i][p[j-1].s];
        }
    }
    int x,y,b,r;
    int m;
    cin>>m;
    while(m--)
    {
        cin>>x>>y>>b>>b>>r;
        x--;
        y--;
        cout<<(a[x][y]<=r)<<'\n';
    }
    return 0;
}
