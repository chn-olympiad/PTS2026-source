#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fr first
#define sc second
#define pii pair<int,int>
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define ro(i,r,l) for(int i=r;i>=l;i--)
const int N=1e5+5;
int Case,n,m;
vector<int>e[N];
vector<int>sx,sy;
namespace Flower{
    void solve(){
        int rt=0;
        fo(i,1,n)
            if (e[i].size()==n-1)
                rt=i;
        cin>>m;
        while (m--){
            int x,y,o0,o1,k;
            cin>>x>>y>>o0>>o1>>k;
            sx.clear(),sy.clear();
            if (!o0)
                sx.push_back(x);
            else{
                sx.push_back(x);
                if (x!=y)
                    sx.push_back(y);
                if (x!=y&&y!=rt&&x!=rt)
                    sx.push_back(rt);
            }
            if (!o1)
                sy.push_back(y);
            else{
                sy.push_back(x);
                if (x!=y)
                    sy.push_back(y);
                if (x!=y&&y!=rt&&x!=rt)
                    sy.push_back(rt);
            }
            int rs=0;
            for (auto x:sx)
                for (auto y:sy){
                    if (x==y)
                        rs++;
                    else if ((x==rt||y==rt)&&k>=2)
                        rs++;
                    else if (k>=3)
                        rs++;
                }
            cout<<rs<<'\n';
        }
    }
}
int dep[N],fa[22][N];
void dfs(int u){
    dep[u]=dep[fa[0][u]]+1;
    for (auto v:e[u]){
        if (v==fa[0][u])
            continue;
        fa[0][v]=u,dfs(v);
    }
}
int lca(int x,int y){
    if (dep[x]>dep[y])
        swap(x,y);
    ro(i,20,0)
        if (dep[y]-dep[x]>=(1ll<<i))
            y=fa[i][y];
    if (y==x)
        return x;
    ro(i,20,0)
        if (fa[i][x]!=fa[i][y])
            x=fa[i][x],y=fa[i][y];
    return fa[0][x];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>Case>>n;
    fo(i,1,n-1){
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if (Case==1){
        Flower::solve();
        return 0;
    }
    if (Case==2){
        cin>>m;
        dfs(1);
        fo(i,1,20)
            fo(j,1,n)
                fa[i][j]=fa[i-1][fa[i-1][j]];
        while (m--){
            int x,y,o0,o1,k;
            cin>>x>>y>>o0>>o1>>k;
            if (!o0&&!o1)
                cout<<(x==y)<<'\n';
            else if (o0&&o1)
                cout<<dep[x]+dep[y]-2*dep[lca(x,y)]+1<<'\n';
            else cout<<"1\n";
        }
    }
    return 0;
}