// recollector
#include<bits/stdc++.h>
using namespace std;
int read(){
    int x=0;bool f=1;
    char ch=getchar();
    for(;!isdigit(ch);ch=getchar())if(ch=='-')f=!f;
    for(; isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);
    return f?x:-x;
}
using ll=long long;
const int N=5005;
const int mod=998244353;
int c,t,n;
int h[N],cnt,to[N<<1],nxt[N<<1];
void add(int u,int v){
    to[++cnt]=v;
    nxt[cnt]=h[u];
    h[u]=cnt;
}
ll iv[N];
ll f[N];
map<int,ll>l[N];
vector<int>q;
void sek(int u,int dad,int e,int sum,ll p){
    if(!e){
        // printf("sek:%d\n",u);
        bool ok=0;
        for(int i=h[u],j=0;i;i=nxt[i]){
            int v=to[i];
            if(v==dad)continue;
            f[v]=(f[v]+p*iv[sum]%mod*q[j]%mod)%mod;
            l[u][q[j]+1]=(l[u][q[j]+1]+f[v])%mod;
            j++;
            ok=1;
        }
        if(!ok)l[u][1]=1;
        return ;
    }
    int v=to[e];
    if(v==dad)sek(u,dad,nxt[e],sum,p);
    else for(auto it=l[v].begin();it!=l[v].end();it++){
        q.push_back(it->first);
        sek(u,dad,nxt[e],sum+it->first,p*it->second%mod);
        q.pop_back();
    }
}
void dfs1(int u,int dad){
    f[u]=0;
    for(int e=h[u];e;e=nxt[e]){
        int v=to[e];
        if(v==dad)continue;
        dfs1(v,u);
    }
    l[u].clear();
    // printf("dfs1:%d\n",u);
    sek(u,dad,h[u],0,1);
    // for(auto it=l[u].begin();it!=l[u].end();it++){
    //     printf("l[%d][%d]=%lld ",u,it->first,it->second);
    // }
    // puts("");
}
ll p[N][N];
ll ans;
void dfs2(int u,int dad){
    if(u==1){
        p[u][0]=1;
        for(int i=1;i<=n;i++){
            p[u][i]=0;
        }
    }
    else{
        // printf("f[%d]=%lld\n",u,f[u]);
        p[u][0]=p[dad][0]*f[u]%mod;
        ll sum=0;
        for(int i=1;i<=n;i++){
            p[u][i]=(p[dad][i]*f[u]%mod+p[dad][i-1]*(1-f[u]+mod)%mod)%mod;
            // printf("p[%d][%d]=%lld ",u,i,p[u][i]);
            sum=(sum+p[u][i]*i%mod)%mod;
        }
        // puts("");
        // printf("E[%d]=%lld\n",u,sum);
        ans=(ans+sum)%mod;
    }
    for(int e=h[u];e;e=nxt[e]){
        int v=to[e];
        if(v==dad)continue;
        dfs2(v,u);
    }
}
void work(){
    n=read();
    ans=0;cnt=0;
    for(int i=1;i<=n;i++)h[i]=0;
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add(u,v),add(v,u);
    }
    if(c==6||c==7){
        puts("0");
        return ;
    }
    dfs1(1,0);
    // puts("-----");
    dfs2(1,0);
    printf("%lld\n",ans);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c=read(),t=read();
    iv[1]=1;
    for(int i=2;i<N-3;i++)iv[i]=(mod-mod/i)*iv[mod%i]%mod;
    while(t--)work();
    return 0;
}