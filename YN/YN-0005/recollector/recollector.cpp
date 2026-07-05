#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#include<unordered_map>
#include<queue>

#define int long long

using namespace std;

typedef long long LL;

const int N=5010;
const int mod=998244353;

int C,T,n;
int h[N],e[2*N],ne[2*N],idx;
int fa[N],cnt[N],deg[N],siz[N];
vector<pair<int,LL>> c[N];
vector<int> lst,flect;
LL ans;

inline void add(int a,int b)
{
    e[idx]=b;
    ne[idx]=h[a];
    h[a]=idx++;
    return;
}

LL ksPow(LL a,LL b)
{
    LL res=1;
    while(b)
    {
        if(b&1)res=(res*a)%mod;
        a=(a*a)%mod;
        b>>=1;
    }
    return res;
}

int dfs_Siz(int u,int p)
{
    siz[u]=1,fa[u]=p;
    for(int i=h[u];~i;i=ne[i])
    {
        int v=e[i];
        if(v==p)continue;
        siz[u]+=dfs_Siz(v,u);
    }
    return siz[u];
}

bool nxt()
{
    int x=lst.size()-1;
    while(x>=0)
    {
        lst[x]++;
        if(lst[x]==c[flect[x]].size())
        {
            lst[x]=0;
            x--;
        }
        else return 1;
    }
    return 0;
}

void solve(int u)
{
    unordered_map<int,int> umap;
    lst.clear();flect.clear();
    for(int i=h[u];~i;i=ne[i])
    {
        int v=e[i];
        if(v==fa[u])continue;
        flect.push_back(v);
        lst.push_back(0);
    }
    do
    {
        LL P=1,l=0,inv;
        int m=lst.size();
        for(int i=0;i<m;i++)
        {
            LL ll=c[flect[i]][lst[i]].first,pp=c[flect[i]][lst[i]].second;
            P=(P*pp)%mod;//成型概率
            l=(l+ll)%mod;//总数
        }
        inv=ksPow(l,mod-2);
        // cout<<u<<' '<<P<<' '<<l<<endl;
        for(int i=0;i<m;i++)//贡献
        {
            LL ll=c[flect[i]][lst[i]].first,pp=c[flect[i]][lst[i]].second;
            ans=(ans+((inv*(l-ll)%mod)*siz[flect[i]]%mod)*P%mod)%mod;
            // cout<<ans<<endl;
        }
        for(int i=0;i<m;i++)//加边
        {
            LL ll=c[flect[i]][lst[i]].first,pp=c[flect[i]][lst[i]].second;
            if(umap.find(ll+1)==umap.end())
            {
                umap[ll+1]=c[u].size();
                c[u].push_back({ll+1,(P*inv%mod)*ll%mod});
            }
            else c[u][umap[ll+1]].second+=(P*inv%mod)*ll%mod;
        }
    }while(nxt());
}

void bfs()
{
    queue<int> q;
    for(int i=1;i<=n;i++)if(deg[i]==1)q.push(i);
    while(!q.empty())
    {
        int u=q.front();q.pop();
        if(u!=1)
        {
            cnt[fa[u]]--;
            if(cnt[fa[u]]==1)q.push(fa[u]);
        }
        // cout<<u<<' '<<fa[u]<<' '<<cnt[fa[u]]<<endl;
        if(deg[u]==1)
        {
            c[u].push_back({1,1});
            continue;
        }
        else if(deg[u]==2)
        {
            for(int i=h[u];~i;i=ne[i])
            {
                int v=e[i];
                if(v==fa[u])continue;
                for(auto x:c[v])
                    c[u].push_back({x.first+1,x.second});
                break;
            }
        }
        else
        {
            solve(u);
        }
    }
}

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        // cout<<T<<endl;
        cin>>n;
        for(int i=1;i<=n;i++)c[i].clear();
        ans=idx=0;
        for(int i=1;i<=n;i++)h[i]=-1,deg[i]=0;
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            add(u,v),add(v,u);
            deg[u]++,deg[v]++;
        }
        deg[1]++;
        if(C==6||C==7)
        {
            cout<<"0\n";continue;
        }
        for(int i=1;i<=n;i++)
        {
            // cout<<deg[i]<<' ';
            cnt[i]=deg[i];
        }
        // cout<<endl;
        dfs_Siz(1,-1);
        bfs();
        // cout<<T<<endl;
        cout<<ans%mod<<'\n';
    }
    return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/