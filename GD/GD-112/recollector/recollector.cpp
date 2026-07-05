#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
const int N=1e6+7;
const int M=5e3+5;
int fastpow(int a,int n){
    int res=1;
    while(n){
        if(n&1) res=res*a%mod;
        a=a*a%mod,n=(n>>1);
    }
    return res;
}
int inverse(int x){
    return fastpow(x,mod-2);
}
vector<int>edge[N];
int c,T;
int inv[N];
int n,res,cnt;

int siz[N],d[N];
int p[M][M];
int lst[N];
int dp[N];
void dfs(int u,int f){
//	cout<<u<<"\n";
    if(edge[u].size()==1&&u!=1){
        siz[u]=d[u]=1;
        p[u][1]=1;
        return;
    }
    siz[u]=d[u]=1;
    int s=0;
    for(auto v:edge[u]){
    	if(v==f) continue;
    	dfs(v,u);
		siz[u]=siz[u]+siz[v];
		cnt=cnt+siz[v];
		d[u]=max(d[u],d[v]+1);
		s=s+d[v];
    }
    for(auto v:edge[u]){
    	if(v==f) continue;
        for(int j=0;j<=s;j++) dp[j]=0;
    	dp[0]=1,s=s-d[v];
	    for(auto vv:edge[u]){
	    	if(vv==f||vv==v) continue;
	        for(int j=0;j<=s;j++) lst[j]=dp[j],dp[j]=0;
	        for(int i=1;i<=d[vv];i++){
	            for(int j=s;j>=i;j--){
	                dp[j]=(dp[j]+lst[j-i]*p[vv][i])%mod;
	            }
	        }
	    }
        for(int i=1;i<=d[v];i++){
        	int pp=p[v][i];
            for(int j=0;j<=s;j++){
            	int val=i*inv[j+i]%mod*pp%mod*dp[j]%mod;
                p[u][i+1]=(p[u][i+1]+val)%mod;
                res=(res+siz[v]*val)%mod;
            }
        }
        s=s+d[v];
    }
//    cout<<u<<" : \n";
//    for(int i=1;i<=d[u];i++) cout<<p[u][i]<<" ";
//    cout<<"\n";
}
void clear(){
    res=cnt=0;
    for(int i=1;i<=n;i++) edge[i].clear(),edge[i].shrink_to_fit();
    memset(p,0,sizeof(p));
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    for(int i=1;i<=M*2;i++) inv[i]=inverse(i);
    while(T--){
        cin>>n;
        clear();
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            edge[u].push_back(v);
            edge[v].push_back(u);
        }
        dfs(1,-1);
        cout<<(cnt-res+mod)%mod<<"\n";
    }
    return 0;
}