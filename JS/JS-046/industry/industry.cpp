#include<bits/stdc++.h>
using namespace std;
struct Set:vector<Set>{
    //what the hell
    //it just works magically
};
ostream&operator<<(ostream&os,const Set&s){
    if(s.empty())return os<<"∅";
    os<<"{";for(auto it=s.begin();it!=s.end();it++)os<<*it<<",}"[it+1==s.end()];return os;
}
const int N=100005;
int id,n,m;
vector<int>g[N];
namespace brute{
    const int N=2005;
    Set a[N][N];
    void getson(int u,int f,Set&s,Set*t){
        s.push_back(t[u]);
        for(int v:g[u])if(v^f)getson(v,u,s,t);
    }
    void dfs(int u,int f,Set*s){
        for(int v:g[u]){
            if(v==f)continue;
            dfs(v,u,s);
            getson(v,u,s[u],s);
        }
        sort(s[u].begin(),s[u].end(),greater<>());
    }
    void init(){
        for(int x=1;x<=n;x++)
            dfs(x,0,a[x]);
        // for(int i=1;i<=n;i++)cerr<<a[1][i]<<endl;
    }
    int solve(int x,int y,int r){
        int res=1;
        for(int z=1;z<=n;z++)res+=a[x][z]>a[x][y];
        return res<=r;
    }
}
namespace flower{
    int rt;
    void init(){
        for(int i=1;i<=n;i++)
            if(g[i].size()!=1)
                rt=i;
        if(!rt)rt=1;
    }
    int solve(int s,int t,int ox,int oy,int r){
        vector<int>pt;
        if(s==t)pt={s};
        else if(s==rt||t==rt)pt={s,t};
        else pt={s,rt,t};
        vector<int>X=(ox?pt:vector<int>{s});
        vector<int>Y=(oy?pt:vector<int>{t});
        int ans=0;
        for(int x:X)for(int y:Y){
            int val;
            if(x==rt){
                if(y==rt)val=1;
                else val=2;
            }else{
                if(y==x)val=1;
                else if(y==rt)val=2;
                else val=3;
            }
            ans+=val<=r;
        }
        return ans;
    }
}
namespace pathlen{
    int dep[N],fa[N][18];
    void dfs(int u,int f){
        fa[u][0]=f;
        for(int i=1;i<=17;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
        dep[u]=dep[f]+1;
        for(int v:g[u])if(v^f)dfs(v,u);
    }
    int lca(int u,int v){
        // cerr<<"lca "<<u<<" "<<v<<endl;
        if(u==v)return u;
        if(dep[u]<dep[v])swap(u,v);
        int dif=dep[u]-dep[v];
        if(!dif)goto e;
        for(int i=__lg(dif);i>=0;i--)
            if(dif>>i&1)
                u=fa[u][i];
        e:if(u==v)return u;
        for(int i=17;i>=0;i--)
            if(fa[u][i]!=fa[v][i])
                u=fa[u][i],v=fa[v][i];
        return fa[u][0];
    }
    int dist(int u,int v){
        return dep[u]+dep[v]-2*dep[lca(u,v)];
    }
    void init(){
        dfs(1,0);
    }
    int solve(int s,int t,int ox,int oy){
        if(!ox&&!oy&&s!=t)return 0;
        if(!ox||!oy)return 1;
        return dist(s,t)+1;
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>id>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    // int mxdeg=0;for(int i=1;i<=n;i++)mxdeg=max(mxdeg,(int)g[i].size());cerr<<mxdeg<<endl;
    if(n<=10)brute::init();
    else if(id==1)flower::init();
    else if(id==2)pathlen::init();
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(n<=10&&ox==0&&oy==0)cout<<brute::solve(s,t,r)<<'\n';
        else if(id==1)cout<<flower::solve(s,t,ox,oy,r)<<'\n';
        else if(id==2)cout<<pathlen::solve(s,t,ox,oy)<<'\n';
    }
    return 0;
}