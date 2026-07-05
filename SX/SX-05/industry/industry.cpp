#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,m,c,du[N],fa[N],son[N],top[N],siz[N],dep[N],dd[N],cnt;
int gs[2010][2010];
vector<int>e[N];
void dfs1(int u,int f){
    siz[u]=1;
    dep[u]=dep[f]+1;
    fa[u]=f;
    for(int v:e[u]){
        if(f==v)continue;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(siz[v]>siz[son[u]])son[u]=v;
    }
}
void dfs2(int u,int t){
    top[u]=t;
    if(son[u])dfs2(son[u],t);
    for(int v:e[u])if(v!=fa[u] and v!=son[u])dfs2(v,v);
}
int lca(int u,int v){
    while(top[u]!=top[v]){
        if(dep[top[u]]<dep[top[v]])swap(u,v);
        u=fa[top[u]];
    }
    return dep[u]>dep[v]?v:u;
}
void ds(int u,int f){
    dd[u]=1;
    gs[u][0]=1;
    for(int v:e[u]){
        if(v==f)continue;
        ds(v,u);
        dd[u]=max(dd[u],dd[v]+1);
        for(int i=0;i<=dd[v];i++)gs[u][i+1]+=gs[v][i];
    }
}
// int ck(int u,int v){
//     if(gs[u]>gs[v])return u;
//     if(gs[u]<gs[v])return v;
//     for(int i=gs[u];gs)
// }
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        du[u]++,du[v]++;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    cin>>m;
    if(c==1){
        int now=0;
        for(int i=1;i<=n;i++){
            if(du[i]==n-1)now=i;
        }
        for(int i=1;i<=m;i++){
            int s,t,o1,o2,r;
            int ans=0;
            cin>>s>>t>>o1>>o2>>r;
            if(s==t)o1=o2=0;
            if(o1 and o2){
                if(s==now or t==now){
                    ans=(1+(r>1))*2;
                }else{
                    ans=(1+(r>1)+(r>2))*2+1+(r>1)*2;
                }
            }else if(o1 and !o2){
                if(s==now){
                    ans=1+(r>1);
                }else{
                    if(t==now){
                        ans=1+(r>1);
                    }else{
                        ans=1+(r>1)+(r>2);
                    }
                }
            }else if(!o1 and o2){
                if(s==now){
                    if(t==now){
                        ans=1;
                    }else{
                        ans=1+(r>1);
                    }
                }else{
                    if(t==s){
                        ans=1;
                    }else if(t==now){
                        ans=1+(r>1);
                    }else{
                        ans=1+(r>2)+(r>1);
                    }
                }                
            }else {
                if(s==now){
                    if(t==now){
                        ans=1;
                    }else{
                        ans=(r>1);
                    }
                }else{
                    if(t==s){
                        ans=1;
                    }else if(t==now){
                        ans=(r>1);
                    }else{
                        ans=(r>2);
                    }
                }
            }
            cout<<ans<<'\n';
        }
        return 0;
    }
    if(c==2){
        dfs1(1,0);
        dfs2(1,1);
        for(int i=1;i<=m;i++){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            int ans=0;
            if(o2 and o1){
                ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
            }else if(o1 or o2)ans=1;
            else ans=(s==t);
            cout<<ans<<'\n'; 
        }
        return 0;
    }
    if(c==5 or c==6 or c==7 or c==8){
        for(int i=1;i<=m;i++){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            int ans=1;
            ds(s,0);
            for(int j=1;j<=n;j++){
                if(dd[j]>dd[t]){ans++;continue;}
                if(dd[j]<dd[t])continue;
                for(int k=dd[t];k>=0;k--){
                    if(gs[j][k]>gs[t][k]){ans++;break;}
                    if(gs[j][k]<gs[t][k]){break;}
                }
            }
            cout<<(ans<=r)<<'\n';
            for(int j=1;j<=n;j++){
                for(int k=0;k<=dd[j];k++){
                    gs[j][k]=0;
                }
                dd[j]=0;
            }            
        }
        return 0;        
    }
    // if(c<=4){
    //     dfs1(1,0);
    //     dfs2(1,1);
    //     for(int i=0;i<=gs[1];i++)nb[1][i]=nb1[1][i];
    //     nb[1][0]=gs[1];
    //     for(int v:e[1]){
    //         dfs(v,1);
    //     }
    // }
    return 0;
}