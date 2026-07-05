#include<bits/stdc++.h>
using namespace std;
int C,n,m,st[100005][17],dfn[100005],dep[100005],f[100005];
vector<int> mp[100005];
int get(int x,int y){ return dfn[x]<dfn[y]?x:y; }
int lca(int u,int v){
    if(u==v) return u;
    u=dfn[u],v=dfn[v];
    if(u>v) swap(u,v);
    u++;
    int L=__lg(v-u+1);
    return get(st[u][L],st[v-(1<<L)+1][L]);
}
void dfs(int u,int fa){
    dep[u]=dep[fa]+1,dfn[u]=++dfn[0],f[u]=fa;
    st[dfn[0]][0]=fa;
    for(auto v:mp[u]) if(v!=fa) dfs(v,u);
}
void init(){
    dfs(1,0);
    for(int i=1;i<17;i++)
        for(int j=1;j+(1<<i)-1<=n;j++) st[j][i]=get(st[j][i-1],st[j+(1<<(i-1))][i-1]);
}
int dis(int u,int v){ return dep[u]+dep[v]-2*dep[lca(u,v)]+1; }
void solve2(){
    scanf("%d",&m);
    while(m--){
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(!ox){
            if(!oy){
                if(s==t) printf("1\n");
                else printf("0\n");
            }else{
                printf("1\n");
            }
        }else{
            if(!oy){
                printf("1\n");
            }else{
                printf("%d\n",dis(s,t));
            }
        }
    }
}
void up(vector<int> &x,int u,int to){
    if(u==to) return;
    x.push_back(u);
    up(x,f[u],to);
}
void solve1(){
    int rt=0;
    for(int i=1;i<=n;i++) if(mp[i].size()!=1) rt=i;
    scanf("%d",&m);
    while(m--){
        int s,t,ox,oy,r;
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        vector<int> a,b;
        a.clear(),b.clear();
        int l=lca(s,t);
        if(ox) up(a,s,l),up(a,t,l),a.push_back(l);
        else a.push_back(s);
        if(oy) up(b,s,l),up(b,t,l),b.push_back(l);
        else b.push_back(t);
        int cnt=0;
        for(auto x:a){
            for(auto y:b){
                int val=0;
                if(x==rt){
                    if(y==rt) val=1;
                    else val=2;
                }else{
                    if(y==x) val=1;
                    else if(y==rt) val=2;
                    else val=3;
                }
                if(val<=r) cnt++;
            }
        }
        printf("%d\n",cnt);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&C,&n);
    for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),mp[u].push_back(v),mp[v].push_back(u);
    init();
    if(C==1){
        solve1();
        return 0;
    }
    if(C==2){
        solve2();
        return 0;
    }

}