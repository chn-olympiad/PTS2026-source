#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5;
int c,q,n;
int s,t,x,y,r;
int in[100005],fa[25][100005],dep[100005],lg[100005];
int sz[100005],wson[100005];
int dis[100005],lf[100005];
int num_edge,head[100005];
struct node{
    int next,to;
}edge[200005];
inline void add_edge(int from,int to){
    edge[++num_edge].next=head[from];
    edge[num_edge].to=to;
    head[from]=num_edge;
}
void dfs2(int u,int fa){
    bool flag=true;
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;
        if(v==fa) continue;
        dfs2(v,u);
        lf[u]+=lf[v];
        dis[u]+=dis[v];
        flag=false;
    }
    if(flag) lf[u]=1;
    dis[u]+=lf[u];
}
void dfs(int u,int fath){
    dep[u]=dep[fath]+1;
    fa[0][u]=fath;
    sz[u]=1;
    for(int i=1;i<=lg[dep[u]];i++) fa[i][u]=fa[i-1][fa[i-1][u]];
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;
        if(v==fath) continue;
        dfs(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[wson[u]]) wson[u]=v;
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]>dep[y]) x=fa[lg[dep[x]-dep[y]]][x];
    if(x==y) return x;
    for(int i=lg[dep[x]];i>=0;i--){
        if(fa[i][x]!=fa[i][y]){
            x=fa[i][x];
            y=fa[i][y];
        }
    }
    return fa[0][x];
}
signed main(){
    freopen("industry12.in","r",stdin);
    freopen("industry12.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        add_edge(u,v);
        add_edge(v,u);
        in[u]++,in[v]++;
    }
    cin>>q;
    if(c==1){
        int ro;
        for(int i=1;i<=n;i++) if(in[i]==n-1){ro=i;break;}
        while(q--){
            cin>>s>>t>>x>>y>>r;
            int cnt=0;
            if(s==ro&&t==ro) cnt++;
            else if(s==ro||t==ro){
                if(x==1&&y==1){
                    cnt+=2;
                    if(r>1) cnt+=2;
                }else if(x==1||y==1){
                    cnt++;
                    if(r>1) cnt++;
                }else if(r>1) cnt++;
            }else{
                if(x==1&&y==1){
                    if(r>1) cnt+=4;
                    if(r>2) cnt+=2;
                    cnt+=3;
                }else if(x==1||y==1){
                    if(r>1) cnt++;
                    if(r>2) cnt++;
                    cnt++;
                }else if(r>2) cnt++;
            }
            cout<<cnt<<'\n';
        }
        return 0;
    }
    for(int i=2;i<=N;i++) lg[i]=lg[i>>1]+1;
    dfs(1,0);
    if(c==2){
        while(q--){
            cin>>s>>t>>x>>y>>r;
            if(x==1&&y==1) cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
            else cout<<"1\n";
        }
        return 0;
    }if(c==3||c==4){
        while(q--){
            cin>>s>>t>>x>>y>>r;
            int tmp=lca(s,t);
            if(tmp==s&&dep[t]-dep[s]==1){
                if(t==wson[s]&&n-sz[s]<=sz[t]) cout<<"1\n";
                else cout<<"0\n";
            }else if(tmp==t&&dep[s]-dep[t]==1){
                if(n-sz[s]>=sz[wson[s]]) cout<<"1\n";
                else cout<<"0\n";
            }else cout<<"0\n";
        }
        return 0;
    }
        while(q--){
            cin>>s>>t>>x>>y>>r;
            dfs2(s,0);
            int cnt=0;
            for(int i=1;i<=n;i++) if(dis[i]>dis[t]) cnt++;
            if(cnt<r) cout<<"1\n";
            else cout<<"0\n";
            memset(dis,0,sizeof(dis));
            memset(lf,0,sizeof(lf));
        }
    return 0;
}
