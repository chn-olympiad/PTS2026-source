#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int f[2005][2005];
int size[N];
int num,b[N*2],p[N],nt[N*2];
void add(int x,int y)
{
    ++num;
    b[num]=y;nt[num]=p[x];p[x]=num;
}
int root;
vector<int>a[2005][2005];
map<pair<pair<int,int>,int>,bool>flag;
void dfs(int x,int fa)
{
    size[x]=1;
    pair<pair<int,int>,int> t;
    t.first.first=root;
    t.first.second=x;
    for(int i=0;i<a[root][fa].size();i++)
    {
        int y=a[root][fa][i];
        t.second=y;
        if(flag[t])continue;
        flag[t]=1;
        a[root][x].push_back(y);
    }
    a[root][x].push_back(x);
    t.second=x;
    flag[t]=1;
    for(int i=p[x];i;i=nt[i])
    {
        int y=b[i];
        if(y==fa)continue;
        dfs(y,x);
        size[x]+=size[y];
    }
}
int C,n;

struct qus
{
    int s,t,ox,oy,r;
}q[N];
struct node
{
    int id,num;
    bool operator < (node s)const
    {
        return num<s.num;
    }
};
int fa[N][30],dep[N];
void dfs2(int x)
{
    for(int i=1;i<=25;i++)
    {
        if((dep[x]<(1<<i)))break;
        fa[x][i]=fa[fa[x][i-1]][i-1];
    }
    for(int i=p[x];i;i=nt[i])
    {
        int y=b[i];
        if(y==fa[x][0])continue;
        fa[y][0]=x;
        dep[y]=dep[x]+1;
        dfs2(y);
    }
}
int lca(int x,int y)
{
    if(dep[x]<dep[y])swap(x,y);
    int t=dep[x]-dep[y];
    for(int i=25;i>=0;i--)
        if(t&(1<<i))
            x=fa[x][i];
    for(int i=25;i>=0;i--)
    {
        if(fa[x][i]!=fa[y][i])
        {
            x=fa[x][i];
            y=fa[y][i];
        }
    }
    if(x==y)return x;
    return fa[x][0];
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int x,y;cin>>x>>y;
        add(x,y);add(y,x);
    }
    if(C==5||C==6||C==7||C==8)
    {
        for(int i=1;i<=n;i++)
        {
            root=i;
            dfs(root,root);
            priority_queue<node>q;
            for(int i=1;i<=n;i++)q.push(node{i,size[i]});
            int cnt=0;
            int R[N]={};
            while(!q.empty())
            {
                node t=q.top();q.pop();
                cnt++;
                if(!R[t.num])R[t.num]=cnt;
            }
            for(int i=1;i<=n;i++)f[root][i]=R[size[i]];
        }
        int Q;cin>>Q;
        for(int i=1;i<=Q;i++)cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
        for(int i=1;i<=Q;i++)
        {
            int s=q[i].s,t=q[i].t,ox=q[i].ox,oy=q[i].oy,r=q[i].r;
            if((!ox)&&(!oy))
                cout<<(f[s][t]<=r)<<'\n';
            else if(ox&&(!oy))
            {
                int ans=0;
                for(int i=0;i<a[s][t].size();i++)
                {
                    int x=a[s][t][i];
                    ans+=(f[x][t]<=r);
                }
                cout<<ans<<'\n';
            }
            else if((!ox)&&oy)
            {
                int ans=0;
                for(int i=0;i<a[s][t].size();i++)
                {
                    int y=a[s][t][i];
                    ans+=(f[s][y]<=r);
                }
                cout<<ans<<'\n';
            }
            else
            {
                int ans=0;
                for(int i=0;i<a[s][t].size();i++)
                {
                    int x=a[s][t][i];
                    for(int j=0;j<a[s][t].size();j++)
                    {
                        int y=a[s][t][j];
                        ans+=(f[x][y]<=r);
                    }
                }
                cout<<ans<<'\n';
            }
        }
    }
    else if(C==2)
    {
        dfs2(1);
        int Q;
        cin>>Q;
        for(int i=1;i<=Q;i++)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if((!ox)&&(!oy))cout<<(s==t)<<'\n';
            else if((!ox)&&oy)cout<<1<<'\n';
            else if(ox&&(!oy))cout<<1<<'\n';
            else cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
        }
    }
    //for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)cerr<<i<<' '<<j<<' '<<f[i][j]<<endl;
}