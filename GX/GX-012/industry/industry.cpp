#include<bits/stdc++.h>
using namespace std;
const int maxn=5e5+10,logn=25;
int c,n,m,u,v,hsh[maxn],s,t,ox,oy,r,dep[maxn],fa[maxn][logn],rnk[maxn],f[maxn];
vector<int>g[maxn];
struct node{
    int s,l,id;
}p[maxn];
bool cmp(node a,node b){
    if(a.l==b.l&&a.s==b.s)
        return abs(t-a.id)<abs(t-b.id);
    if(a.l==b.l)
        return a.s>b.s;
    return a.l>b.l;
}
void solveA(){
    int rt=0;
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i=1;i<=n;i++)
        if(g[i].size()==n-1){
            rt=i;
            break;
        }
    scanf("%d",&m);
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        if(!ox&&!oy){
            if(s==t)
                printf("1\n");
            else{
                if(s!=rt&&t!=rt)
                    printf("%d\n",(r>=3));
                else if(s==rt)
                    printf("%d\n",(r>=2));
                else if(t==rt)
                    printf("%d\n",(r>=2));
            }
        }
        else if(!ox&&oy){
            if(s==t)
                printf("1\n");
            else{
                if(s!=rt&&t!=rt)
                    printf("%d\n",1+(r>=2)+(r>=3));
                else if(s==rt)
                    printf("%d\n",1+(r>=2));
                else if(t==rt)
                    printf("%d\n",1+(r>=2));
            }
        }
        else if(!oy&&ox){
            if(s==t)
                printf("1\n");
            else{
                if(s!=rt&&t!=rt)
                    printf("%d\n",1+(r>=2)+(r>=3));
                else if(s==rt)
                    printf("%d\n",1+(r>=2));
                else if(t==rt)
                    printf("%d\n",1+(r>=2));
            }
        }
        else{
            if(s==t)
                printf("1\n");
            else{
                if(s!=rt&&t!=rt){
                    printf("%d\n",3+(r>=2)*4+2*(r>=3));
                }
                else if(s==rt)
                    printf("%d\n",2+(r>=2)+(r>=2));
                else if(t==rt)
                    printf("%d\n",2+(r>=2)+(r>=2));
            }
        }
    }
}
void dfs(int x,int f){
    dep[x]=dep[f]+1;
    fa[x][0]=f;
    for(int i=1;i<logn;i++)
        fa[x][i]=fa[fa[x][i-1]][i-1];
    for(int i=0;i<g[x].size();i++){
        int to=g[x][i];
        if(to==f)
            continue;
        dfs(to,x);
    }
}
int lca(int u,int v){
    if(dep[u]>dep[v])
        swap(u,v);
    int d=dep[v]-dep[u];
    for(int i=0;d;i++,d>>=1)
        if(d&1)
            v=fa[v][i];
    if(u==v)
        return u;
    for(int i=logn-1;i>=0;i--)
        if(fa[u][i]!=fa[v][i])
            u=fa[u][i],v=fa[v][i];
    return fa[u][0];
}
int dist(int x,int y){
    int l=lca(x,y);
    return dep[x]+dep[y]-dep[l]-dep[fa[l][0]];
}
void solve2(){
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    scanf("%d",&m);
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        printf("%d\n",(ox&&oy?dist(s,t):((ox||oy)?1:(s==t))));
    }
}
void bdfs(int x,int fa){
    p[x].s=1,p[x].l=0;
    p[x].id=x;
    f[x]=fa;
    bool flag=false;
    for(int i=0;i<g[x].size();i++){
        int to=g[x][i];
        if(to==fa)
            continue;
        flag=true;
        bdfs(to,x);
        p[x].l+=p[to].l;
        p[x].s+=p[to].s;
    }
    p[x].l+=!flag;
}
int calc(int s,int t){
    bdfs(s,0);
    sort(p+1,p+1+n,cmp);
    for(int i=1;i<=n;i++){
        rnk[p[i].id]=i;
    }
    return (rnk[t]<=r);
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d",&c);
    if(c==1){
        solveA();
        return 0;
    }
    if(c==2){
        solve2();
        return 0;
    }
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    scanf("%d",&m);
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        printf("%d\n",calc(s,t));
    }
    return 0;
}
//jin nian sheng xuan zhen de tai nan le
//hai yao zai jia ba jin
//ming nian jia you
//xian hui gui whk le QwQ
//4+4+?
