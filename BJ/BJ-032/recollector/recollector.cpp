#include<iostream>
#include<vector>
using namespace std;
const int maxn=5005;
const int mod=998244353;
typedef long long ll;
int cid,T,n,dp[maxn][maxn],buf[maxn],buf_[maxn],len[maxn],val[maxn],inv[maxn];
vector<int> tree[maxn];
int power(int x,int y){
    int res=1;
    for(;y;y>>=1,x=(ll)x*x%mod)if(y&1)res=(ll)res*x%mod;
    return res;
}
void add(int& x,const int& y){(x+=y)>=mod?x-=mod:0;}
void dfs(int s,int fa){
    len[s]=1;
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==fa)continue;
        dfs(s_,s);
        len[s]=max(len[s],1+len[s_]);
    }
    buf[0]=1;int sz=0;
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==fa)continue;
        for(int i=sz+1;i<=sz+len[s_];++i)buf[i]=0;
        for(int i=sz;i>=0;--i){
            for(int u=1;u<=len[s_];++u){
                add(buf[i+u],(ll)buf[i]*dp[s_][u]%mod);
            }
            buf[i]=0;
        }
        sz+=len[s_];
    }
    for(int i=1;i<=len[s];++i)dp[s][i]=0;
    if(len[s]==1)dp[s][1]=1;
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==fa)continue;
        val[s_]=0;
        int ls=0;
        for(int i=1;i<=len[s_];++i)if(dp[s_][i]){ls=i;break;}
        int iv=power(dp[s_][ls],mod-2);
        for(int i=0;i<=sz;++i)buf_[i]=buf[i];
        for(int i=0;i<=sz-len[s_];++i){
            buf_[i]=(ll)buf_[i+ls]*iv%mod;
            for(int u=ls;u<=len[s_];++u){
                add(buf_[i+u],(ll)(mod-buf_[i])*dp[s_][u]%mod);
            }
        }
        for(int i=1;i<=len[s_];++i)for(int u=0;u<=sz-len[s_];++u){
            int gl=(ll)buf_[u]*dp[s_][i]%mod*i%mod*inv[i+u]%mod;
            //if(s==1)printf("%d %d %d %d %d\n",s_,i,u,gl,buf_[u]);
            add(val[s_],gl);
            add(dp[s][1+i],gl);
        }
    }
    //for(int i=1;i<=len[s];++i)printf("%d %d %d\n",s,i,dp[s][i]);
}
void dfs_(int s,int fa){
    for(int j=0;j<tree[s].size();++j){
        int s_=tree[s][j];
        if(s_==fa)continue;
        add(val[s_],val[s]);
        dfs_(s_,s);
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>cid>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;++i)tree[i].clear();
        for(int i=1;i<n;++i){
            int u,v;cin>>u>>v;
            tree[u].push_back(v);
            tree[v].push_back(u);
        }
        for(int i=1;i<=n;++i)inv[i]=power(i,mod-2);
        dfs(1,0);
        for(int i=2;i<=n;++i)val[i]=(mod+1-val[i])%mod;
        dfs_(1,0);
        int ans=0;
        for(int i=2;i<=n;++i)add(ans,val[i]);
        cout<<ans<<'\n';
    }
    return 0;
}