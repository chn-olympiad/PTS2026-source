#include <bits/stdc++.h>
#define pii pair<int,int>
#define mkp make_pair
#define fir first
#define sec second
using namespace std;

const int MAXN=1e5+5;

int n,m;
vector<int> G[MAXN];
int fa[MAXN],top[MAXN],siz[MAXN],hson[MAXN],dep[MAXN];

void dfs1(int u){
    siz[u]=1;dep[u]=dep[fa[u]]+1;
    for(int v:G[u]){
        if(v==fa[u]) continue;
        fa[v]=u;dfs1(v);
        siz[u]+=siz[v];
        if(!hson[u] || siz[v]>siz[hson[u]]) hson[u]=v;
    }
}
void dfs2(int u,int h){
    top[u]=h;
    if(hson[u]) dfs2(hson[u],h);
    for(int v:G[u]){
        if(v==fa[u] || v==hson[u]) continue;
        dfs2(v,v);
    }
}
int LCA(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        x=fa[top[x]];
    }
    return dep[x]<dep[y]?x:y;
}

vector<int> d[MAXN];
int md[MAXN],rk[MAXN];

void dfs(int u){
    md[u]=1;
    for(int v:G[u]){
        if(v==fa[u]) continue;
        fa[v]=u;dfs(v);
        md[u]=max(md[u],md[v]+1);
    }
    d[md[u]].push_back(u);
}//

vector<pii > s[MAXN];
bool cmp(int x,int y){return s[x]<s[y];}

int solve(int y){
    int t=0;
    for(int i=1;i<=n;++i) s[i].clear(),rk[i]=0;
    for(int i=2;i<=n;++i){
        if(!d[i].size()) continue;
        for(int x:d[i]){
            for(int v:G[x]){
                if(v==fa[x]) continue;
                s[x].push_back(mkp(-md[v],rk[v]));
            }
            sort(s[x].begin(),s[x].end());
        }
        sort(d[i].begin(),d[i].end(),cmp);
        int cnt=0;
        rk[d[i][0]]=0;
        for(int j=1;j<(int)d[i].size();++j){
            if(s[d[i][j]]==s[d[i][j-1]]) ++cnt;
            rk[d[i][j]]=j-cnt;
        }
        if(i>md[y]) t+=d[i].size();
    }
//    printf("[%d]\n",rk[y]);
    return rk[y]+1+t;
}//

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    int c;
    scanf("%d%d",&c,&n);
    if(c==1){
        int u,v,x=1;
        for(int i=1;i<n;++i){
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        for(int i=1;i<=n;++i) if(G[i].size()>1) x=i;
        int S,t,r,ox,oy;
        scanf("%d",&m);
        while(m--){
            scanf("%d%d%d%d%d",&S,&t,&ox,&oy,&r);
            if(S==t){
                printf("1\n");
                continue;
            }
            if(S==x || t==x){
                if(ox==1 && oy==1){
                    printf("%d\n",2+2*(2<=r));
                    continue;
                }
                if(ox^oy){
                    printf("%d\n",1+(2<=r));
                    continue;
                }
                printf("%d\n",(2<=r));
                continue;
            }
            if(ox==0 && oy==0){
                printf("%d\n",3<=r);
                continue;
            }
            if(ox==0 && oy==1){
                printf("%d\n",min(r,3));
                continue;
            }
            if(ox==1 && oy==0){
                printf("%d\n",min(r,3));
                continue;
            }
            int res=0;
            for(int k:{1,2,3,1,2,2,1,2,3}) res+=(k<=r);
            printf("%d\n",res);
        }
    }if(c==2){
        int u,v;
        for(int i=1;i<n;++i){
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs1(1);dfs2(1,1);
        int x,y,r,ox,oy;
        scanf("%d",&m);
        while(m--){
            scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
            if(ox && oy){
                printf("%d\n",dep[x]+dep[y]-2*dep[LCA(x,y)]+1);
                continue;
            }
            if(ox^oy){
                printf("1\n");
                continue;
            }
            printf("%d\n",x==y);
        }
    }
    int u,v;
    for(int i=1;i<n;++i){
        scanf("%d%d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }

    int x,y,r,ox,oy;
    scanf("%d",&m);
    while(m--){
        scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
        fa[x]=0;for(int i=1;i<=n;++i) d[i].clear();
        dfs(x);
        printf("%d\n",solve(y)<=r);
        //ox=oy=0
    }
    return 0;
}
