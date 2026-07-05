#include<bits/stdc++.h>
using namespace std;
int dp[5010][5010],sz[5010];
int h[5010],to[10010],nxt[10010],id,inv[10010],ans,dep[5010],n,d[5010];
const int mod=998244353;
void add(int i,int j){
	to[id]=j;
	nxt[id]=h[i];
	d[j]++;
	h[i]=id++;
}
int p(int i,int j){
	int ans=1;
	while(j){
		if(j%2)ans=1ll*ans*i%mod;
		i=1ll*i*i%mod;
		j>>=1;
	}
	return ans;
}
int sum[5010],tmp[5010];
void dfs(int i,int f){
	for(int j=h[i];j!=-1;j=nxt[j]){
		if(to[j]==f)continue;
		dfs(to[j],i);
	}
	sum[0]=1;
	tmp[0]=0;
	for(int i=1;i<=n;i++)sum[i]=tmp[i]=0;
	for(int j=h[i];j!=-1;j=nxt[j]){
		if(to[j]==f)continue;
		for(int k=0;k<=sz[i];k++){
			for(int l=0;l<=sz[to[j]];l++){
				tmp[k+l]=(tmp[k+l]+1ll*sum[k]*dp[to[j]][l])%mod;
			}
		}
		for(int k=0;k<=n;k++){
			sum[k]=tmp[k],tmp[k]=0;
		}
		sz[i]+=sz[to[j]];
	}
	if(d[i]==1&&f){
		dp[i][1]=1;
		sz[i]++;
		return;
	}
	for(int j=h[i];j!=-1;j=nxt[j]){
		if(to[j]==f)continue;
		for(int j=0;j<=sz[i];j++)tmp[j]=0;
		int x=0,iv;
		while(!dp[to[j]][x])x++;
		iv=p(dp[to[j]][x],mod-2);
		for(int l=0;l<=sz[i]-sz[to[j]];l++){
			int u=sum[l+x];
			for(int k=x+1;k<=sz[to[j]]&&k<l+x;k++){
				u=(u-1ll*tmp[l+x-k]*dp[to[j]][k]%mod+mod)%mod;
			}
			tmp[l]=1ll*u*iv%mod;
		}
		for(int k=0;k<=sz[to[j]];k++){
			for(int l=0;l<=sz[i]-sz[to[j]];l++){
				int u=1ll*inv[k+l]*k%mod*tmp[l]%mod*dp[to[j]][k]%mod;
				dp[i][k+1]=(dp[i][k+1]+u)%mod;
				ans=(ans+1ll*u*sz[to[j]])%mod;
			}
		}
	}
	sz[i]++;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	for(int i=1;i<=10000;i++)inv[i]=p(i,mod-2);
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++)h[i]=-1,d[i]=0,sz[i]=0,dep[i]=0;
		for(int i=1;i<=n;i++){
			for(int j=0;j<=n;j++)dp[i][j]=0;
		}
		ans=0;
		id=0;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		dfs(1,0);
		ans=mod-ans;
		for(int i=2;i<=n;i++)ans=(ans+sz[i])%mod;
		cout<<ans<<endl;
	}
	return 0;
}

