#include <bits/stdc++.h>
using namespace std;

int c,t;
int n;
vector<int> g[5007];
int pr[5007][5007],dp[5007][5007],iv[5007];
int res1[5007],res2[5007],res3[5007],res4[5007];
int mn[5007],mx[5007],siz[5007];
int inv[5007],ans;
const int mod=998244353;
int qpow(int a,int b){
	int r=1;
	while(b){
		if(b&1) r=1ll*r*a%mod;
		a=1ll*a*a%mod;
		b=b>>1;
	}
	return r;
}
void dfs(int u,int fa){
	siz[u]=1;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	res1[0]=1,res2[0]=0;
	mn[u]=mx[u]=0;
	for(int v:g[u]){
		if(v==fa) continue;
		//cout<<u<<"->"<<v<<endl;
		/*if(u==5){
			for(int j=0;j<=15;j++) cout<<res1[j]<<" "<<res2[j]<<endl;
		}*/
		for(int j=mx[u];j>=mn[u];j--){
			for(int i=mn[v];i<=mx[v];i++){
				//if(v==7) cout<<"$"<<pr[v][i]<<" "<<dp[v][i]<<endl;
				res1[i+j]=(res1[i+j]+1ll*res1[j]*pr[v][i])%mod;
				res2[i+j]=(res2[i+j]+(1ll*dp[v][i]+1ll*siz[v]*pr[v][i]%mod)*res1[j]+1ll*pr[v][i]*res2[j])%mod;
			}
			res1[j]=res2[j]=0;
		}
		mn[u]+=mn[v];
		mx[u]+=mx[v];
	}
	
	//cout<<"sum"<<endl;
	//for(int j=mn[u];j<=mx[u];j++) cout<<u<<" "<<j<<" "<<res1[j]<<"???"<<res2[j]<<endl;
	if(siz[u]==1){
		mn[u]=mx[u]=1;
		pr[u][1]=1;
		dp[u][1]=0;
		iv[u]=1;
		res1[0]=res2[0]=0; 
		return;
	}
	for(int i=0;i<=mx[u]+1;i++) pr[u][i]=dp[u][i]=0;
	int a=mn[u]+1,b=0;
	for(int v:g[u]){
		if(v==fa) continue;
		for(int j=mn[u];j<=mx[u];j++) res3[j]=res1[j],res4[j]=res2[j];
		for(int j=mn[u]-mn[v];j<=mx[u]-mx[v];j++){
			int x=mn[v];
			assert(pr[v][x]>0);
			res1[j]=1ll*res1[j+x]*iv[v]%mod;
			res2[j]=(1ll*res2[j+x]-(1ll*dp[v][x]+1ll*siz[v]*pr[v][x]%mod)*res1[j]%mod+mod)%mod;
			res2[j]=1ll*res2[j]*iv[v]%mod;
			for(int i=mn[v]+1;i<=mx[v];i++){
				res1[i+j]=(res1[i+j]-1ll*res1[j]*pr[v][i]%mod+mod)%mod;
				res2[i+j]=(1ll*res2[i+j]-(1ll*dp[v][i]+1ll*siz[v]*pr[v][i]%mod)*res1[j]%mod-1ll*pr[v][i]*res2[j]%mod+2ll*mod)%mod;
			}
		}
		a=min(a,mn[v]+1);
		b=max(b,mx[v]+1);
		for(int j=mn[u]-mn[v];j<=mx[u]-mx[v];j++){
			for(int i=mn[v];i<=mx[v];i++){
				int c=1ll*i*inv[i+j]%mod;
				pr[u][i+1]=(pr[u][i+1]+1ll*res1[j]*pr[v][i]%mod*c)%mod;
				dp[u][i+1]=(dp[u][i+1]+(1ll*res2[j]*pr[v][i]%mod+1ll*dp[v][i]*res1[j]%mod)%mod*c)%mod;
			}
		}
		for(int j=mn[u];j<=mx[u];j++) res1[j]=res3[j],res2[j]=res4[j];
	}
	for(int j=0;j<=mx[u]+1;j++) res1[j]=res2[j]=res3[j]=res4[j]=0;
	mn[u]=a,mx[u]=b;
	iv[u]=qpow(pr[u][a],mod-2);
	//cout<<u<<" range "<<mn[u]<<" "<<mx[u]<<endl;
	//for(int j=a;j<=b;j++) cout<<j<<"!"<<pr[u][j]<<" "<<dp[u][j]<<endl; 
	assert(iv[u]>0);
	if(u==1){
		ans=0;
		for(int j=a;j<=b;j++) ans=(ans+dp[u][j])%mod;
	}
}
void subt(){
	//cout<<"test"<<endl;
	cin>>n;
	//cout<<n<<endl;
	for(int i=1;i<=n;i++) g[i].clear(),inv[i]=qpow(i,mod-2);
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		//cout<<u<<" "<<v<<endl;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	cout<<ans<<endl;
}
signed main(){
	freopen("recollector.in" ,"r",stdin );
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--) subt();
}
