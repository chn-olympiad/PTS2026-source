#include<bits/stdc++.h>
using namespace std;//{0}>0
const int N=1e5+9;
int c,n,m,rt1=1,fa[N][18],dep[N],f[2009][2009];//gunmu
vector<int>e[N];set<int>qx;
struct ys{multiset<ys>ms;int id;}p[N];
bool operator!=(const ys u,const ys v);
bool operator==(const ys u,const ys v){
    if(u.ms.size()!=v.ms.size())return 0;
    auto it1=u.ms.begin(),it2=v.ms.begin();
    for(;it1!=u.ms.end();it1++,it2++)
        if((*it1)!=(*it2))return 0;
    return 1;
}
bool operator!=(const ys u,const ys v){return!(u==v);}
bool operator<(const ys u,const ys v){//>
    auto it1=u.ms.begin(),it2=v.ms.begin();
    for(;it1!=u.ms.end()&&it2!=v.ms.end();it1++,it2++)
        if((*it1)!=(*it2))return(*it1)<(*it2);
    return u.ms.size()>v.ms.size();
}
void dfs(int u){
    dep[u]=1+dep[fa[u][0]];
    for(int i=1;i<18;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int i=0,v;i<e[u].size();i++){
        if((v=e[u][i])==fa[u][0])continue;
        fa[v][0]=u;dfs(v);
    }
}
int lca(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int i=17;i>=0;i--)if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
    if(u==v)return u;
    for(int i=17;i>=0;i--)if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
int dst(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)];}
int c1f(int u,int v){
    if(u==v)return 1;
    if(u==rt1||v==rt1)return 2;
    return 3;
}
struct Q{int x,y,r;}q[N];
void dfs1(int u,int ft){
    p[u].ms=multiset<ys>();p[u].id=u;
    for(int i=0,v;i<e[u].size();i++){
        if((v=e[u][i])==ft)continue;
        dfs1(v,u);
        p[u].ms.insert(p[v].ms.begin(),p[v].ms.end());
        p[u].ms.insert(p[v]);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        e[u].push_back(v);e[v].push_back(u);
    }
    if(c==1&&e[1].size()==1)rt1=e[1][0];
    dfs(rt1);
    cin>>m;for(int _=0;_<m;_++){
        int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
        if(s==t&&c&&c<=2){cout<<"1\n";continue;}
        if(c==2){
            if(!ox)cout<<oy<<"\n";
            else if(oy)cout<<dst(s,t)+1<<"\n";
            else cout<<"1\n";
            continue;
        }
        if(c==1){
            vector<int>xo,yo;int rs=0;
            xo.push_back(s);yo.push_back(t);
            if(ox){
                xo.push_back(t);
                if(s!=rt1&&t!=rt1)xo.push_back(rt1);
            }
            if(oy){
                yo.push_back(s);
                if(s!=rt1&&t!=rt1)yo.push_back(rt1);
            }
            for(int i=0;i<xo.size();i++)for(int j=0;j<yo.size();j++)
                rs+=(c1f(xo[i],yo[j])<=r);
            cout<<rs<<"\n";continue;
        }
        q[_]={s,t,r};
        if(s!=t)qx.insert(s);
    }
    if(c&&c<=2)return 0;
    for(auto it=qx.begin();it!=qx.end();it++){
        dfs1(*it,0);sort(p+1,p+1+n);
        for(int i=1;i<=n;i++){
            if(i<2||p[i]!=p[i-1])f[*it][p[i].id]=i;
            else f[*it][p[i].id]=f[*it][p[i-1].id];
        }
    }
    for(int i=0;i<m;i++){
        if(q[i].x==q[i].y)cout<<"1\n";
        else cout<<(int)(f[q[i].x][q[i].y]<=q[i].r)<<"\n";
    }
    return 0;
}
