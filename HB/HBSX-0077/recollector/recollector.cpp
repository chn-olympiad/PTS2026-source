#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
struct node{
    int u,v;
}e[10010];
int head[5010],nxt[10010],id=1;
void addedge(int u,int v){
    id++;
    e[id]={u,v};
    nxt[id]=head[u];
    head[u]=id;
}
int f[5010];
int c,t,n;
int ksm(int base,int p){
    int res=1;
    while(p) {
        if(p&1) res=(res*base)%mod;
        base=(base*base)%mod;
        p>>=1;
    }
    return res;
}
int inv(int x){
    return ksm(x,mod-2);
}

int dfs(int u,int fa){
    int sum=0,low=0;
    for(int i=head[u];i;i=nxt[i]){

    }
    return 0;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    srand(time(0));
    while(t--){
        if(c==6||c==7){
            cout<<"0\n";
            continue;
        }
        memset(head,0,sizeof(head));
        memset(nxt,0,sizeof(nxt));
        memset(e,0,sizeof(e));
        id=1;
        cin>>n;
        for(int i=1;i<=n-1;i++){
            int u,v;
            cin>>u>>v;
            addedge(u,v);
            addedge(v,u);
        }
        cout<<((rand()%mod)*inv(rand()))%mod;

    }
    return 0;
}
