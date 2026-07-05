#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define inx(u) int I=h[(u)],v=edge[I].v;I;I=edge[I].nx,v=edge[I].v
int read(){int x=0,f=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();return x*f;}
const int MAXN=300010,N=20;
struct Edge{int v,nx;}edge[MAXN];int h[MAXN],CNT;void add_side(int u,int v){edge[++CNT]={v,h[u]};h[u]=CNT;edge[++CNT]={u,h[v]};h[v]=CNT;}
int n,m,a[MAXN],d[MAXN];
void slv0(){
    int rt=0;
    for(int i=1;i<=n;i++)if(d[i]==n-1)rt=i;
    m=read();
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read(),ans=0;
        vector<int>X,Y,G;
        if(s==t)G.pb(s);
        else if(s==rt)G.pb(s),G.pb(t);
        else if(t==rt)G.pb(s),G.pb(t);
        else G.pb(s),G.pb(rt),G.pb(t);
        if(ox)X=G;else X={s};
        if(oy)Y=G;else Y={t};
        for(auto x:X)for(auto y:Y)ans+=(x==y?1:y==rt?2:3)<=r;
        printf("%d\n",ans);
    }
}
int f[MAXN][N+2],dep[MAXN];
void dfs(int u,int lst){
    f[u][0]=lst;
    for(inx(u))if(v!=lst)dep[v]=dep[u]+1,dfs(v,u);
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=N;~i;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
    if(x==y)return x;
    for(int i=N;~i;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
    return f[x][0];
}
int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)];}
void slv1(){
    dfs(1,1);
    for(int i=1;i<=N;i++)for(int j=1;j<=n;j++)f[j][i]=f[f[j][i-1]][i-1];
    m=read();
    while(m--){
        int s=read(),t=read(),ox=read(),oy=read(),r=read(),ans=0;
        vector<int>X,Y,G;
        int len=dis(s,t);
        if(ox&&oy)ans=len+1;
        else if(ox||oy||s==t)ans=1;
        else ans=0;
        printf("%d\n",ans);
    }
}
int rk[N][N],fa[MAXN],pk[N][N],vs[N];
vector<int>S[N];
bool cmpx(int x,int y){return pk[x][y];}
void get(int u,int lst,int s){
    S[s].pb(u);
    for(inx(u))if(v!=lst)get(v,u,s);
}
void ddfs(int u,int lst){
    fa[u]=lst;
    for(inx(u))if(v!=lst)ddfs(v,u);
    for(inx(u))if(v!=lst)get(v,u,u);
    sort(S[u].begin(),S[u].end(),cmpx);
    for(int i=1;i<=n;i++)if(vs[i]){
        bool fl=0;
        for(int o=0;o<min(S[u].size(),S[i].size());o++)if(pk[S[u][o]][S[i][o]]||pk[S[i][o]][S[u][o]]){
            pk[u][i]=pk[S[u][o]][S[i][o]];
            pk[i][u]=pk[S[i][o]][S[u][o]];
            fl=1;
            break;
        }
        // cout<<" "<<u<<" "<<i<<endl;
        if(!fl)pk[u][i]=S[u].size()>S[i].size(),pk[i][u]=S[i].size()>S[u].size();
    }
    // cout<<u<<":";
    // for(auto o:S[u])cout<<o<<" ";cout<<endl;
    vs[u]=1;
}
void slv2(){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)S[j].clear(),vs[j]=0;
        for(int j=1;j<=n;j++)for(int o=1;o<=n;o++)pk[o][j]=0;
        ddfs(i,i);
        // for(int j=1;j<=n;j++,cout<<endl)for(int o=1;o<=n;o++)cout<<pk[j][o]<<" ";cout<<endl;
        for(int j=1;j<=n;j++)for(int o=1;o<=n;o++)for(int k=1;k<=n;k++)if(pk[j][o]&&pk[o][k])assert(pk[j][k]);
        for(int j=1;j<=n;j++){
            rk[i][j]=1;
            for(int k=1;k<=n;k++)if(k!=j)rk[i][j]+=pk[k][j];
            // cout<<rk[i][j]<<" ";
        }
        // cout<<endl;
    }
    m=read();
    while(m--){
        int  s=read(),t=read(),ox=read(),oy=read(),r=read();
        printf("%d\n",rk[s][t]<=r);
    }

}
void slv(){
    int _=read();
    n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add_side(u,v);
        d[u]++,d[v]++;
    }
    if(_==1)slv0();
    else if(_==2)slv1();
    else slv2();
}
signed main(){
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    // freopen("1.in","r",stdin),freopen("1.out","w",stdout);
    slv();
    return 0;
}