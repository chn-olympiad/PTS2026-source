#include<bits/stdc++.h>
using namespace std;
const int N=300009;
int n,m,u,v,rt,tot,num,pre[N],nx[N],h[N],pp[N],ver[N],nxt[N],a[N],b[N],c[N],d[N],e[N],f[N],g[N],o[N],p[N],oo[N];
vector<int> to[N],qq[N];
void dfs3(int x,int fa){
    c[x]=0;
    for(int i=h[x];i;i=nx[i]){
        if(ver[i]!=fa){
            dfs3(ver[i],x);
            c[x]=max(c[x],c[ver[i]]);
        }
    }
    c[x]++;
    oo[x]=c[x];
    to[c[x]].emplace_back(x);
}
void solve(){
    int tt;
    for(int i=1;i<=n;i++)o[i]=0;
    for(int i=1;i<=2*n;i++)to[i].clear();
    dfs3(rt,0);
    tot=c[rt];
    for(int i=1;i<=c[rt];i++){
        nxt[i-1]=i;
    }
    tt=0;
//    cout<<rt<<" "<<c[rt]<<endl;
    for(int i=1;i<=c[rt];i++){
        while(tt!=i){
            pre[nxt[tt]]=tt;
            g[nxt[tt]]=g[tt]+1;
            tt=nxt[tt];
//            cout<<i<<" "<<tt<<" "<<nxt[tt]<<endl;
        }
        tt=pre[tt];
        while(tt!=i-1){
            for(auto j:to[tt]){
                if(!o[j]){
                    o[j]=g[tt];
                    if(p[oo[f[j]]]!=tt){
                        p[oo[f[j]]]=tt;
                        tot++;
                        nxt[tot]=nxt[oo[f[j]]];
                        nxt[oo[f[j]]]=tot;
                        to[tot].emplace_back(f[j]);
                        oo[f[j]]=tot;
                    }
                }
            }
        }
    }
    for(int i=1;i<=n;i++)o[i]=0;
    tt=tot;
    tot=1;
    while(tt){
        num=0;
        for(auto i:to[tt]){
            if(!o[i]){
                o[i]=tot;
                num++;
            }
        }
        tot+=num;
        tt=pre[tt];
    }
    for(int i:qq[rt]){
        if(o[b[i]]<=e[i]){
            pp[i]=1;
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int x,y;
    scanf("%d",&x);
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        tot++;
        nx[tot]=h[u];
        ver[tot]=v;
        h[u]=tot;
        tot++;
        nx[tot]=h[v];
        ver[tot]=u;
        h[v]=tot;
    }
    scanf("%d",&m);
    for(int i=1;i<=m;i++){
        scanf("%d%d%d%d%d",a+i,b+i,&x,&y,e+i);
        qq[a[i]].emplace_back(i);
    }
//    dfs1(1,0);
//    int tt=rt;
//    dfs2(rt,0);
//    int mm=d[tt];
//    for(int i=1;i<=mm/2;i++)tt=f[tt];
//    rt=tt;
    for(rt=1;rt<=n;rt++){
        solve();
    }
    for(int i=1;i<=m;i++){
        printf("%d\n",pp[i]);
    }
    return 0;
}
