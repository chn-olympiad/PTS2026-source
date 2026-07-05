#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef pair<ll,int> pli;
typedef double dou;
const int N=1e6+10;
const int M=1e5+10;
const ll mod=998244353;
#define ul u<<1
#define ur u<<1|1
ll read(){
    ll x=0,f=1;
    char ch=getchar();
    while(ch>'9'||ch<'0'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}
int he[M],ne[M],e[M],idx;
int n,m,siz[M],fat[M],dm;
bool st[M];
ll len[M],sum[M],f[M],ans;
vector<int> ce[2048];
int cnt;
void add(int x,int y){
    e[idx]=y;ne[idx]=he[x];he[x]=idx++;
}
ll ksm(ll x,ll y){
    ll res=1;
    while(y){
        if(y&1) res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
void dfs1(int u,int fa){
    fat[u]=fa;
    siz[u]=1;
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa) continue;
        dfs1(v,u);
        siz[u]+=siz[v];
    }
    if(siz[u]==1) return;
    cnt++;
    //printf("u:%d\n",u);
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa) continue;
        ce[cnt].push_back(v);
    }

}
void dfs3(int u,int fa){
    if(siz[u]==1){
        len[u]=1;return ;
    }else len[u]=0;
    sum[u]=0;
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa) continue;
        dfs3(v,u);
        if(st[v]) len[u]=max(len[u],len[v]+1);
        //else len[u]=max(len[u],len[v]);
        sum[u]+=len[v];
    }
}
void com(int u,int fa){
    //f[u]=0;
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa) continue;
        if(st[v]) f[v]+=f[u];
        else f[v]+=f[u]+1;
        com(v,u);
    }
}
ll dfsp(int u,int fa){
    ll res=1;
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa) continue;
        if(st[v]) res=res*ksm(sum[u],mod-2)%mod*len[v]%mod;
        res=res*dfsp(v,u)%mod;
    }
    return res;
}
vector<int> tmp;
void dfs2(int u){
    if(u==cnt+1){
        for(int i=2;i<=n;i++) f[i]=0;
        dfs3(1,0);
        com(1,0);
        ll res=0;
        for(int i=2;i<=n;i++) res+=f[i];
        sort(tmp.begin(),tmp.end());
        /*for(int i=0;i<tmp.size();i++) cout<<tmp[i]<<" ";
        cout<<"\n";
        //cout<<"\n";
        printf("res:%lld p:%lld\n",res,dfsp(1,0));*/
        res=res*dfsp(1,0)%mod;
        ans=(ans+res)%mod;
        return ;
    }
    for(int i=0;i<ce[u].size();i++){
        st[ce[u][i]]=1;
        tmp.push_back(ce[u][i]);
        dfs2(u+1);
        tmp.erase(tmp.begin()+u-1);
        st[ce[u][i]]=0;
    }
}
void solve1(){
    n=read();
    ans=0;cnt=0;
    for(int i=1;i<n;i++){
        int u,v;
        u=read();v=read();
        add(u,v);add(v,u);
    }
    dfs1(1,0);
    /*for(int i=1;i<=n;i++) printf("u:%d v:%d\n",fat[i],i);
    cout<<"\n";*/
    dfs2(1);
    printf("%lld\n",ans);
    /*for(int i=1;i<=cnt;i++){
        for(int j=0;j<ce[i].size();j++) cout<<ce[i][j]<<" ";
        cout<<"\n";
    }*/
    for(int i=1;i<=cnt;i++) ce[i].clear();
    for(int i=1;i<=idx;i++) he[i]=-1;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    memset(he,-1,sizeof(he));
    c=read();T=read();
    while(T--){
        solve1();
    }
    return 0;
}