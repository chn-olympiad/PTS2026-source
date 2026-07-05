#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m;
namespace s1{
    int ru[N],rt,cnt=0;
    int s,t,ox,oy,r;
    inline void che(int now){
        if(now==rt){
            if(oy==0) cnt+=((t==rt)?(1<=r):(2<=r));
            else{
                if(s==rt&&t==rt) cnt+=(1<=r);
                else if(s!=rt&&t!=rt) cnt+=(1<=r)+2*(2<=r);
                else cnt+=(1<=r)+(2<=r);
            }
        }
        else{
            if(oy==0||t==s){
                if(now==t) cnt+=(1<=r);
                else if(t==rt) cnt+=(2<=r);
                else cnt+=(3<=r);
            }
            else{// t!=s
                if(s==now){
                    cnt+=(1<=r)+(2<=r);
                    if(t!=rt) cnt+=(3<=r);
                }
                else if(t==now){
                    cnt+=(1<=r)+(2<=r);
                    if(s!=rt) cnt+=(3<=r);
                }
                else if(s==rt||t==rt) cnt+=(2<=r)+(3<=r);
                else cnt+=(2<=r)+2*(3<=r);
            }
        }
    }
    void solve(){
        for(int i=1;i<n;++i){
            int u,v;
            cin>>u>>v;
            ru[u]++;
            ru[v]++;
            if(ru[u]>1)rt=u;
            if(ru[v]>1)rt=v;
        }
        cin>>m;
        while(m--){
            cnt=0;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0||s==t) che(s);
            else{//sx==1
                che(s);
                che(t);
                if(s!=rt&&t!=rt) che(rt);
            }
            cout<<cnt<<"\n";
        }
    }
}
vector<int>g[N];
int dep[N],st[N][22];
void dfs(int i,int fa){
    dep[i]=dep[fa]+1;
    st[i][0]=fa;
    for(int j=1;(1<<j)<=dep[i];++j) st[i][j]=st[st[i][j-1]][j-1];
    for(int v:g[i]){
        if(v==fa)continue;
        dfs(v,i);
    }
}
inline int lca(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int j=20;j>=0;j--){
        if((1<<j)<=dep[u]-dep[v]) u=st[u][j];
    }
    if(u==v)return u;
    for(int j=20;j>=0;--j){
        if(st[u][j]!=st[v][j]) u=st[u][j],v=st[v][j];
    }
    return st[u][0];
}
inline int dis(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)]+1;}
void solve2(){
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    dfs(1,0);
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0){
            if(oy==0) cout<<(s==t)<<"\n";
            else cout<<"1\n";
        }
        else{
            if(oy==0) cout<<"1\n";
            else cout<<dis(s,t)<<"\n";
        }
    }
}
namespace s3{//how to solve with (r==2) ???
    int f[505][505];
    int dfn[N],tot=0;
    int rev[N];
    struct node{
        vector<int>g;
    }a[505];
    int yu[505][505];//-1 unknown 0 <  1 >  2=
    int cmp_vec(int u,int v){
        if(yu[u][v]!=-1) return yu[u][v];
        if(v==0){
            yu[u][v]=1,yu[v][u]=0;
            return 1;
        }
        if(u==0){
            yu[u][v]=0,yu[v][u]=1;
            return 0;
        }
        for(int j=0;j<min(a[u].g.size(),a[v].g.size());++j){
            int res=cmp_vec(a[u].g[j],a[v].g[j]);
            if(res!=2){
                yu[u][v]=res,yu[v][u]=res^1;
                return res;
            }
        }
        if(a[u].g.size()==a[v].g.size())
            yu[u][v]=yu[v][u]=2;
        else{
            yu[u][v]=(a[u].g.size()>a[v].g.size());
            yu[v][u]=yu[u][v]^1;
        }
        return yu[u][v];
    }
    bool cmp(int u,int v){// a[u].g  a[v].g
        if(yu[u][v]!=-1)return yu[u][v];
        for(int j=0;j<min(a[u].g.size(),a[v].g.size());++j){
            int res=cmp_vec(a[u].g[j],a[v].g[j]);
            if(res!=2){
                yu[u][v]=res,yu[v][u]=res^1;
                return res;
            }
        }
        //if(a[u].g.size()==a[v].g.size())cout<<u<<" "<<v<<"????\n";
        if(a[u].g.size()==a[v].g.size()){
            yu[u][v]=2;
            yu[v][u]=2;
            return 1;
        }
        yu[u][v]=(a[u].g.size()>a[v].g.size());
        yu[v][u]=yu[u][v]^1;
        return yu[u][v];
    }
    void dfs2(int i,int fa){
        dfn[i]=++tot;
        rev[tot]=i;
        for(int v:g[i]){
            if(v==fa)continue;
            dfs2(v,i);
        }
        if(dfn[i]==tot){
            a[i].g.emplace_back(0);
            return;
        }
        for(int j=dfn[i]+1;j<=tot;++j)
            a[i].g.emplace_back(rev[j]);
        sort(a[i].g.begin(),a[i].g.end(),cmp);
    }
    int id[505];
    void solve(){
        for(int i=1;i<n;++i){
            int u,v;
            cin>>u>>v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
        for(int i=1;i<=n;++i){//////////////////////////////////////////////////////////////
            for(int j=0;j<=n;++j){
                a[j].g.clear();
                for(int k=0;k<=n;++k)yu[j][k]=-1;
            }
            yu[0][0]=2;
            tot=0;
            dfs2(i,0);
            for(int j=1;j<=n;++j)id[j]=j;
            sort(id+1,id+n+1,cmp);
            for(int j=1;j<=n;++j){
                f[i][id[j]]=j;
                if(j>1&&cmp_vec(id[j-1],id[j])==2)f[i][id[j]]=f[i][id[j-1]];
            }
            /*cout<<yu[2][0]<<" "<<yu[0][2]<<"??\n";
            cout<<yu[5][9]<<" "<<yu[9][5]<<"??\n";*/
            /*for(int j=1;j<=n;++j){
                for(int k:a[j].g)cout<<k<<" ";
                cout<<"\n";
            }*/
        }
        cin>>m;
        //cout<<yu[2][8]<<"??";
        /*for(int j=1;j<=n;++j)cout<<f[4][j]<<" ";
        cout<<"\n";*/
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            cout<<(f[s][t]<=r)<<"\n";
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>n;
    if(c==1) s1::solve();
    else if(c==2) solve2();
    else s3::solve();
    return 0;
}
