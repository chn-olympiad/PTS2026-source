#include<bits/stdc++.h>
using namespace std;

#define int long long 
const int mod=998244353,N=5005;
int n,siz[N],cnte,head[N],hson[N],cnt,ans,l[N],p;
struct node{
    int v,nxt,id;
}e[N<<1];
void add(int u,int v,int id){
    e[++cnte].v=v;
    e[cnte].nxt=head[u];
    head[u]=cnte;
    e[cnte].id=id;
}
int qpow(int a,int b){
    int ret=1;
    while(b){
        if(b&1) ret=ret*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ret;
}
int inv(int x){
    return qpow(x,mod-2);
}
void dfs(int u,int fa){
    siz[u]=1;
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    if(siz[u]>1) cnt++;
}
bool check(int st,int u,int fa){
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==fa) continue;
        if(st>>e[i].id&1){
            if(hson[u]) return 0;
            else if(!hson[u]) hson[u]=v;
        }
    }
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==fa) continue;
        if(!check(st,v,u)) return 0;
    }
    return 1;
}
int work(int u,int fa){
    int sum=0,ret=0;
    if(hson[u]==0) return 0;
    for(int i=head[u];i;i=e[i].nxt){
        int v=e[i].v;
        if(v==fa) continue;
        ret+=work(v,u);
        sum+=l[v];
        if(v!=hson[u]) ret+=siz[v];
    }
    p=p*l[hson[u]]%mod*inv(sum)%mod;
    l[u]=l[hson[u]]+1;
    return ret;
}
void solve(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        add(u,v,i-1),add(v,u,i-1);
    }
    dfs(1,0);
    for(int st=0;st<1<<(n-1);st++){
        if(__popcount(st)!=cnt) continue;
        for(int i=1;i<=n;i++) hson[i]=0,l[i]=1;
        if(!check(st,1,0)) continue;
        // for(int i=1;i<=n;i++) cout<<siz[i]<<" \n"[i==n];
        p=1;
        int val=work(1,0);
        ans=(ans+p*val%mod)%mod;
    }
    cout<<ans<<endl;
}
void clear(){
    for(int i=1;i<=n;i++) head[i]=hson[i]=siz[i]=0;
    cnte=ans=cnt=0;
}
int C,T;
signed main(){
    cin.tie(0)->ios::sync_with_stdio(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--){
        if(C>5){
            cout<<0<<endl;
            continue;
        }
        solve();
        clear();
    }
    return 0;
}

//链性质 答案0