#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=5e3+5,mod=998244353;
ll t,n,m,dp[N][N],sum[N],nsum[N],sz[N],inv[N],sz1,de[N],mde[N],ans;
vector<ll>v[N],e;
ll qp(ll x,ll y){
	ll ct=1;
	while(y){
		if(y&1)ct=ct*x%mod;
		x=x*x%mod,y>>=1;
	}
	return ct;
}
void ins(ll x){
	for(ll j=0;j<=sz1;j++)nsum[j]=sum[j],sum[j]=0;
	for(ll j=0;j<=sz1;j++){
		for(ll k=1;k<=sz[x];k++)(sum[j+k]+=nsum[j]*dp[x][k])%=mod;
	}
	sz1+=sz[x];
}
void era(ll x){
	for(ll j=0;j<=sz1;j++)nsum[j]=sum[j],sum[j]=0;
	ll mn=0;
	for(ll j=1;j<=sz[x];j++){
		if(dp[x][j]!=0){
			mn=j;
			break;
		}
	}
	ll pp=qp(dp[x][mn],mod-2);
	for(ll j=1;j<=sz1-sz[x];j++){
		sum[j]=nsum[j+mn]*pp%mod;
		for(ll k=1;k<=sz[x];k++)(nsum[j+k]+=mod-sum[j]*dp[x][k]%mod)%=mod;
	}
	sz1-=sz[x];
}
void dfs(ll x,ll y){
	e.clear();
	for(ll i:v[x]){
		if(i!=y)e.push_back(i);
	}
	v[x]=e;
	sz[x]=1,de[x]=mde[x]=de[y]+1;
	for(ll i:v[x]){
		dfs(i,x);
		sz[x]+=sz[i],mde[x]=max(mde[x],mde[i]);
	}
	for(ll i=0;i<=n;i++)dp[x][i]=0;
	if(v[x].size()==0){
		dp[x][1]=1;
		return;
	}
	if(v[x].size()==1){
		for(ll i=1;i<=sz[x];i++)dp[x][i]=dp[v[x][0]][i-1];
		return;
	}
	if(v[x].size()==2){
		ll a1=v[x][0],a2=v[x][1];
		for(ll i=1;i<=sz[a1];i++){
			for(ll j=1;j<=sz[a2];j++){
				ll op=(dp[a1][i]*dp[a2][j])%mod*inv[i+j]%mod;
				(dp[x][i+1]+=op*i)%=mod;
				(dp[x][j+1]+=op*j)%=mod; 
				(ans+=op*j%mod*sz[a1]+op*i%mod*sz[a2])%=mod;
			}
		}
		return;
	}
	sz1=0;
	for(ll i=1;i<=n;i++)sum[i]=0;
	sum[0]=1;
	for(ll i=1;i<v[x].size();i++)ins(v[x][i]);
	for(ll i=1;i<=sz1;i++){
		for(ll j=1;j<=sz[v[x][0]];j++){
			ll op=sum[i]*dp[v[x][0]][j]%mod*inv[i+j]%mod;
			(dp[x][j+1]+=op*j)%=mod;
			(ans+=op*i%mod*sz[v[x][0]])%=mod;
		}
	}
	for(ll o=1;o<v[x].size();o++){
		era(v[x][o]);
		ins(v[x][o-1]);
		for(ll i=1;i<=sz1;i++){
			for(ll j=1;j<=sz[v[x][o]];j++){
				ll op=sum[i]*dp[v[x][o]][j]%mod*inv[i+j]%mod;
				(dp[x][j+1]+=op*j)%=mod;
				(ans+=op*i%mod*sz[v[x][o]])%=mod;
			}
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(ll i=1;i<N;i++)inv[i]=qp(i,mod-2);
	inv[0]=1;
	cin>>t>>t;
	while(t--){
		cin>>n,ans=0;
		for(ll i=1;i<=n;i++)v[i].clear();
		for(ll i=1,x,y;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}
