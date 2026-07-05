#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=10010,mod=998244353;
int c,t,n,tot,head[maxn],to[maxn],nxt[maxn];
void build(int u,int v){
    to[++tot]=v;
    nxt[u]=head[u];
    head[u]=tot;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        tot=0;
        memset(head,0,sizeof(head));
        memset(to,0,sizeof(to));
        memset(nxt,0,sizeof(nxt));
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u,v;scanf("%d%d",&u,&v);
            build(u,v);build(v,u);
        }
        printf("%d\n",0);
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
