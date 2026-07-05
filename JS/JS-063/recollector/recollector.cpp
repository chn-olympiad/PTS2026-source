#include<bits/stdc++.h>
#define ll long long
#define N 5005
#define M 998244353
using namespace std;
struct star{
    int next,to;
}e[N<<1];
int c,T,n,m,head[N],ans[N],cnt,p[N],siz[N],fa[N];
ll dp[N][N],val[N];
vector<int>dep[N];
void add(int u,int v){
    e[++cnt].next=head[u];
    head[u]=cnt,e[cnt].to=v;
}
int ksm(int x,int y,int p){
    int res=1; x%=p;
    while(y){
        if(y&1) res=1ll*res*x%p;
        y>>=1,x=1ll*x*x%p;
    }return res;
}
void calc(int x,int z,int tot){
    if(!z){
        ll sum=0,pro=1;
        for(int i=1;i<tot;i++) sum+=val[i],pro=(pro*p[i])%M;
        for(int i=head[x],j=1;i;i=e[i].next,j++){
            int y=e[i].to,k=1ll*val[j]*pro%M*ksm(sum,M-2,M)%M;
            if(y==fa[x]) continue;
            dp[x][val[j]+1]+=k,ans[y]+=k;
            dp[x][val[j]+1]%=M,ans[y]%=M;
        }
        return;
    }
    int y=e[z].to;
    for(int i=0;i<dep[y].size();i++){
        val[tot]=dep[y][i],p[tot]=dp[y][val[tot]];
        calc(x,e[z].next,tot+1);
    }
}
void dfs1(int x,int f){
    siz[x]=1,fa[x]=f;
    for(int i=head[x];i;i=e[i].next){
        int y=e[i].to;
        if(y==f) continue;
        dfs1(y,x),siz[x]+=siz[y];
    }
}
void dfs2(int x){
    for(int i=head[x];i;i=e[i].next) dfs2(e[i].to);
    calc(x,head[x],1); int fl=0;
    for(int i=1;i<=n;i++) if(dp[x][i]) dep[x].push_back(i),fl=1;
    if(!fl) dep[x].push_back(1),dp[x][1]=1;
}
signed main(){
    ios::sync_with_stdio(false);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n,cnt=0;
        for(int i=1;i<=n;i++){
            head[i]=ans[i]=0;
            for(int j=0;j<dep[i].size();j++) dp[i][dep[i][j]]=0;
            dep[i].clear();
        }
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            add(u,v),add(v,u);
        }
        dfs1(1,0),cnt=0;
        for(int i=1;i<=n;i++) head[i]=0;
        for(int i=2;i<=n;i++) add(fa[i],i);
        dfs2(1); ll fans=0;
        for(int i=2;i<=n;i++) fans+=1ll*siz[i]*(1+M-ans[i])%M,fans%=M;
        cout<<fans<<'\n';
    }
    return 0;
}