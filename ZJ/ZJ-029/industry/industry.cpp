#include<bits/stdc++.h>
#define ull unsigned long long
#define pa pair<ull,ull>
#define pa2 pair<int,pa>
#define fi first
#define se second
#define N 100050
using namespace std;
int Ceshidian;
int zhongxin=0;
int suan(int x,int y){
    if(Ceshidian==1){
        if(x==zhongxin){
            if(y==x)return 1;
            else return 2;
        }
        else {
            if(y==x)return 1;
            else if(y==zhongxin)return 2;
            else return 3;
        }
    }
    return 0;
}
vector<int>g[N];
int a[N],fa[N],dep[N];
void dfs(int u){
    for(int v:g[u]){
        if(v==fa[u])continue;
        dep[v]=dep[u]+1;
        fa[v]=u;
        dfs(v);
    }
    return;
}
int tiao[25][N];
int lca(int u,int v){
    if(dep[u]>dep[v])swap(u,v);
    int cnt=dep[v]-dep[u];
    for(int i=20;i>=0;i--){
        if((cnt>>i)&1)v=tiao[i][v];
    }
    if(u==v)return u;
    for(int i=20;i>=0;i--){
        if(tiao[i][u]!=tiao[i][v]){
            u=tiao[i][u];
            v=tiao[i][v];
        }
    }
    return tiao[0][u];
}
unsigned long long haxi1[N];
unsigned long long haxi2[N];
int yezi[N];
int zuiyuan[N];
int siz[N];
vector<int>bijiao[N];
map<pair<pa,pa>,int>mp[N];
bool cmp(int x,int y){
    if(zuiyuan[x]!=zuiyuan[y])return zuiyuan[x]<zuiyuan[y];
    if(haxi1[x]==haxi1[y]&&haxi2[x]==haxi2[y])return 0;
    if(yezi[x]||yezi[y])return 0;
    if(mp[zuiyuan[x]].count({{haxi1[x],haxi2[x]},{haxi1[y],haxi2[y]}})){
        return mp[zuiyuan[x]][{{haxi1[x],haxi2[x]},{haxi1[y],haxi2[y]}}];
    }
    int siz1=siz[x],siz2=siz[y];
    for(int i=0;i<min(siz1,siz2);i++){
        if(cmp(bijiao[x][i],bijiao[y][i])){
            mp[zuiyuan[x]][{{haxi1[x],haxi2[x]},{haxi1[y],haxi2[y]}}]=1;
            mp[zuiyuan[x]][{{haxi1[y],haxi2[y]},{haxi1[x],haxi2[x]}}]=0;
            return 1;
        }
        else if(cmp(bijiao[y][i],bijiao[x][i])){
            mp[zuiyuan[x]][{{haxi1[y],haxi2[y]},{haxi1[x],haxi2[x]}}]=1;
            mp[zuiyuan[x]][{{haxi1[x],haxi2[x]},{haxi1[y],haxi2[y]}}]=0;
            return 0;
        }
    }
    mp[zuiyuan[x]][{{haxi1[x],haxi2[x]},{haxi1[y],haxi2[y]}}]=siz1<siz2;
    mp[zuiyuan[x]][{{haxi1[y],haxi2[y]},{haxi1[x],haxi2[x]}}]=siz2<siz1;
    return siz1<siz2;
}
void dfshaxi(int u,int f){
    zuiyuan[u]=1;
    haxi1[u]=11451412;
    haxi2[u]=19198104;
    int erzishu=0;
    bijiao[u].clear();
    siz[u]=0;
    for(int v:g[u]){
        if(v!=f){
            erzishu++;
            siz[u]++;
            dfshaxi(v,u);
            bijiao[u].push_back(v);
            zuiyuan[u]=max(zuiyuan[u],zuiyuan[v]+1);
            haxi1[u]+=haxi1[v];
            haxi2[u]+=haxi2[v];
        }
    }
    if(erzishu==0)yezi[u]=1;
    else yezi[u]=0;
    haxi1[u]^=erzishu;
    haxi1[u]=(haxi1[u]<<15)^haxi1[u];
    haxi1[u]+=erzishu;
    haxi2[u]=(haxi2[u]<<17)^haxi2[u];
    sort(bijiao[u].begin(),bijiao[u].end(),cmp);
    reverse(bijiao[u].begin(),bijiao[u].end());
    return;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&Ceshidian);
    int n;scanf("%d",&n);
    for(int i=1;i<n;i++){
        int u,v;scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(Ceshidian==1){
        for(int i=1;i<n;i++){
            if(g[i].size()==n-1)zhongxin=i;
        }
    }
    fa[1]=0;dep[1]=1;dfs(1);
    for(int i=1;i<=n;i++)tiao[0][i]=fa[i];
    for(int j=1;j<=20;j++){
        for(int i=1;i<=n;i++){
            tiao[j][i]=tiao[j-1][tiao[j-1][i]];
        }
    }
    int q;scanf("%d",&q);
    while(q--){
        int s,t,ox,oy,rank;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&rank);
        if(Ceshidian==1){
            vector<int>lucheng;
            if(s==t)lucheng.push_back(s);
            else if(s==zhongxin||t==zhongxin){
                lucheng.push_back(s);
                lucheng.push_back(t);
            }
            else {
                lucheng.push_back(s);
                lucheng.push_back(t);
                lucheng.push_back(zhongxin);
            }
            vector<int>jihe1,jihe2;
            if(ox==0)jihe1.push_back(s);
            else jihe1=lucheng;
            if(oy==0)jihe2.push_back(t);
            else jihe2=lucheng;
            int ans=0;
            for(int i:jihe1){
                for(int j:jihe2){
                    ans+=(suan(i,j)<=rank);
                }
            }
            printf("%d\n",ans);
        }
        else if(Ceshidian==2){
            int lc=lca(s,t);
            if(ox==0&&oy==0){
                if(s==t)puts("1");
                else puts("0");
            }
            else if(ox==1&&oy==1){
                printf("%d\n",dep[s]+dep[t]-2*dep[lc]+1);
            }
            else {
                puts("1");
            }
        }
        else {
            for(int i=1;i<=n;i++)mp[i].clear();
            dfshaxi(s,0);
            int paimin=1;
            for(int i=1;i<=n;i++){
                if(cmp(t,i))paimin++;
            }
            if(paimin<=rank)puts("1");
            else puts("0");
        }
    }
    return 0;
}