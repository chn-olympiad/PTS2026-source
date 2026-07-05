#include<bits/stdc++.h>
using namespace std;

const int maxn=1e5+5;
int c,n,u,v,m,s,t,ox,oy,r,f[maxn][20],dep[maxn];
vector<int> g[maxn];

void add(int u,int v){
    g[u].push_back(v);
}

void dfs(int u,int fa){
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v==fa) continue;
        f[v][0]=u,dep[v]=dep[u]+1,dfs(v,u);
    }
}
void prep(){
    for(int i=1;i<=19;i++){
        for(int u=1;u<=n;u++){
            f[u][i]=f[f[u][i-1]][i-1];
        }
    }
}

int LCA(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=19;i>=0;i--){
        if(dep[u]-dep[v]>=(1<<i)) u=f[u][i];
    }
    if(u==v) return u;
    for(int i=19;i>=0;i--){
        if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
    }
    return f[u][0];
}
int dis(int u,int v){
    int w=LCA(u,v);
    return dep[u]+dep[v]-2*dep[w];
}
int a[5],b[5],ra=0,rb=0,rt=0;
int judge(int x,int y){
    if(x==y) return 1;
    if(x==rt || y==rt) return 2;
    else return 3;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    scanf("%d",&c);
    scanf("%d",&n);
    for(int i=1;i<=n-1;i++) scanf("%d%d",&u,&v),add(u,v),add(v,u);

    if(c==1){
        for(int i=1;i<=n;i++){
            if(g[i].size()>=n-1) rt=i;
        }
    }
    else if(c==2){
        dep[1]=0,dfs(1,0);prep();
    }
    scanf("%d",&m);
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        ra=0,rb=0;
        if(c==1){
            if(s==t){
                a[1]=s,ra=1;
                b[1]=s,rb=1;
            }
            else{
                if(ox==1){
                    a[1]=s,a[2]=t,ra=2;
                    if(s!=rt && t!=rt) a[3]=rt,ra=3;
                }
                else a[1]=s,ra=1;

                if(oy==1){
                    b[1]=s,b[2]=t,rb=2;
                    if(s!=rt && t!=rt) b[3]=rt,rb=3;
                }
                else b[1]=t,rb=1;
            }

            int res=0;
            for(int i=1;i<=ra;i++){
                for(int j=1;j<=rb;j++){
                    if(judge(a[i],b[j])<=r) res++;
                }
            }
            printf("%d\n",res);
        }
        else if(c==2){
            if(ox==1 && oy==1) printf("%d\n",dis(s,t)+1);
            else if(ox==0 && oy==0) printf("%d\n",(s==t?1:0));
            else printf("%d\n",1);
        }
    }
    return 0;
}
