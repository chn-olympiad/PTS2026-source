#include<bits/stdc++.h>
using namespace std;
#define N 2005
vector<int>T[N],G[N*2];
int n;
int f[N*2][N*2],pa[N],dfn[N],dfr[N],tot,vis[N*2];
bool cmp(int x,int y){
    // printf("cmp %d %d\n",x,y);
    if(f[x][y]!=2)return f[x][y]==1;
    if(f[y][x]!=2){
        f[x][y]=-f[y][x];
        return f[x][y]==1;
    }
    if(!vis[x]){
        sort(G[x].begin(),G[x].end(),cmp);
        vis[x]=1;
    }
    if(!vis[y]){
        sort(G[y].begin(),G[y].end(),cmp);
        vis[y]=1;
    }
    int len=min(G[x].size(),G[y].size());
    for(int i=0;i<len;i++){
        int u=G[x][i],v=G[y][i];
        cmp(u,v);
        if(f[u][v]){
            f[x][y]=f[u][v];
            break;
        }
    }
    if(f[x][y]!=2)return f[x][y]==1;
    if(G[x].size()==G[y].size())f[x][y]=0;
    else if(G[x].size()<G[y].size())f[x][y]=-1;
    else f[x][y]=1;
    return f[x][y]==1;
}
void dfs1(int x,int fa){
    pa[x]=fa;
    dfn[x]=dfr[x]=++tot;
    for(int v:T[x])if(v!=fa){
        dfs1(v,x);
        dfr[x]=dfr[v];
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int cid;
    scanf("%d",&cid);
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        T[u].push_back(v);
        T[v].push_back(u);
    }
    dfs1(1,0);
    for(int i=1;i<=n*2;i++)for(int j=1;j<=n*2;j++)f[i][j]=2;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)if(j!=i){
            if(dfn[j]>=dfn[i] && dfn[j]<=dfr[i]){
                G[i].push_back(j);
            }
            else{
                if(dfn[i]>=dfn[j] && dfn[i]<=dfr[j]){
                    if(j+n!=n+1)G[i+n].push_back(j+n);
                }
                else G[i+n].push_back(j);
            }
        }
    }
    // for(int i=1;i<=n*2;i++){
    //     for(int j=1;j<=n*2;j++)cmp(i,j),printf("\n");
    //     printf("\n");
    // }for(int i=1;i<=n*2;i++){
    //     for(int j=1;j<=n*2;j++)printf("%d ",f[i][j]);
    //     printf("\n");
    // }
    // printf("* %d\n",(int)G[5].size());
    int Q;
    scanf("%d",&Q);
    while(Q--){
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        // printf("s=%d\n",s);
        if(s==t){
            printf("%d\n",1<=r);
            continue;
        }
        int sum=2;
        if(dfn[s]>=dfn[t]  && dfn[s]<=dfr[t]){
            int tmp=s;
            while(pa[tmp]!=t)tmp=pa[tmp];
            t=tmp+n;
        }
        for(int i=2;i<=n;i++){
            int u=i;
            if(dfn[s]>=dfn[u] && dfn[s]<=dfr[u])u+=n;
            sum+=cmp(u,t);
            // printf("f[%d][%d]=%d\n",t,u,f[t][u]);
        }
        printf("%d\n",sum<=r);
    }
    return 0;
}