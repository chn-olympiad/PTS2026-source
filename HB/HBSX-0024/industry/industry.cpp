#include<cstdio>
#include<vector>
using namespace std;
#define N 100005
int C;
int n,m;
int dep[N],son[N],top[N],siz[N],fa[N];
vector<int>G[N];
void dfs1(int x,int f){
    fa[x]=f;
    dep[x]=dep[f]+1;
    siz[x]=1;
    for(int c:G[x]){
        if(c==f) continue;
        dfs1(c,x);
        siz[x]+=siz[c];
        if(siz[c]>siz[son[x]]) son[x]=c;
    }
}
void dfs2(int x,int f){
    if(!top[x]) top[x]=x;
    if(son[x]) top[son[x]]=top[x],dfs2(son[x],x);
    for(int c:G[x]){
        if(c==f) continue;
        if(c==son[x]) continue;
        dfs2(c,x);
    }
}
int sf;
void swap(int&x,int&y){sf=x,x=y,y=sf;}
int lca(int x,int y){
    while(top[x]!=top[y]){
        if(dep[top[x]]<dep[top[y]]) y=fa[top[y]];
        else x=fa[top[x]];
    }
    return dep[x]<dep[y]?x:y;
}
int pf(int a){return a*a;}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&C,&n);
    for(int c=1,u,v;c<n;c++){
        scanf("%d%d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    scanf("%d",&m);
    dfs1(1,0);
    dfs2(1,0);
    if(C==1){
        int root;
        if(G[1].size()>1) root=1;
        else root=G[1][0];
        for(int c=0,s,t,ox,oy,r;c<m;c++){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(r==1){
                if(ox==1){
                    if(oy==1){
                        int tmp=lca(s,t);
                        printf("%d\n",dep[s]+dep[t]-dep[tmp]*2+1);
                    }
                    else puts("1");
                }
                else{
                    if(oy==1) puts("1");
                    else puts(s==t?"1":"0");
                }
            }
            else if(r==2){
                if(ox==1){
                    if(oy==1){
                        if(s==t) puts("1");
                        else if(s!=root&&t!=root) puts("7");
                        else puts("4");
                    }
                    else{
                        if(s==t) puts("1");
                        else puts("2");
                    }
                }
                else{
                    if(oy==1){
                        if(s==t) puts("1");
                        else puts("2");
                    }
                    else{
                        if(s!=t&&s!=root&&t!=root) puts("0");
                        else puts("1");
                    }
                }
            }
            else{
                int tmp=lca(s,t);
                if(ox+oy==0) puts("1");
                else if(ox+oy==1) printf("%d\n",dep[s]+dep[t]-dep[tmp]*2+1);
                else printf("%d\n",pf(dep[s]+dep[t]-dep[tmp]*2+1));
            }
        }
    }
    else if(C==2){
        for(int c=0,s,t,ox,oy,r;c<m;c++){
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox==1){
                if(oy==1){
                    int tmp=lca(s,t);
                    printf("%d\n",dep[s]+dep[t]-dep[tmp]*2+1);
                }
                else puts("1");
            }
            else{
                if(oy==1) puts("1");
                else puts(s==t?"1":"0");
            }
        }
    }
    return 0;
}
/*
13:18 8分暴力大概是写完了。
13:21 考试延长了15分钟，但不知道我能不能多写一个暴力。
*/