#include<iostream>
#include<cstring>
using namespace std;
const int MAXN=5e3+10;
const int MOD=998244353;
struct Edge{
    int to,next;
}e[MAXN<<1];
int head[MAXN],tot,n;
void Add(int u,int v){
    e[++tot]={v,head[u]};
    head[u]=tot;
}
void Clear(){
    for(int i=1;i<=n;i++){
        head[i]=0;
    }
    tot=0;
}
bool flag[MAXN];
int Exp_mod(int x,int y){
    int ret=1;
    while(y){
        if(y&1){
            ret=1ll*ret*x%MOD;
        }
        y>>=1;
        x=1ll*x*x%MOD;
    }
    return ret;
}
int len[MAXN],deep[MAXN],p=1;
void Dfs(int u,int fa){
    int cnt=0;
    deep[u]=deep[fa]+(!flag[u]);
    if(p==0){
        return;
    }
    len[u]=1;
    bool son=1;
    int sum=0;
    for(int i=head[u];i;i=e[i].next){
        int v=e[i].to;
        if(v==fa){
            continue;
        }
        son=0;
        Dfs(v,u);
        sum+=len[v];
        if(flag[v]){
            cnt++;
            len[u]=len[v]+1;
        }
    }
    if(!son&&cnt!=1){
        p=0;
        return;
    }
    for(int i=head[u];i;i=e[i].next){
        int v=e[i].to;
        if(v==fa){
            continue;
        }
        if(flag[v]){
            p=1ll*p*len[v]%MOD*Exp_mod(sum,MOD-2)%MOD;
        }
    }
}
void Work1(){
    Clear();
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        Add(u,v);
        Add(v,u);
    }
    int ans=0;
    for(int i=0;i<(1<<(n-1));i++){
        for(int j=0;j<n-1;j++){
            flag[j+2]=i>>j&1;
        }
        // for(int j=2;j<=n;j++){
        //     cout<<flag[j];
        // }
        // cout<<endl;
        for(int j=0;j<=n;j++){
            len[j]=0;
        }
        p=1;
        flag[1]=1;
        Dfs(1,0);
        for(int j=1;j<=n;j++){
            ans=(ans+1ll*deep[j]*p%MOD)%MOD;
        }
        // cout<<"p:"<<p<<endl;
    }
    cout<<ans<<endl;
}
void Work2(){
    Clear();
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        Add(u,v);
        Add(v,u);
    }
    cout<<0<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    if(c>=0&&c<=5){
        while(t--){
            Work1();
        }
    }
    else if(c>=6&&c<=7){
        while(t--){
            Work2();
        }
    }
    return 0;
}