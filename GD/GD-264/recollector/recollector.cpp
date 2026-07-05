#include<bits/stdc++.h>
#define int long long 
using namespace std;
int c,T,n,ans,Fa[5005],Son[5005],vis[5005],len[5005],cnt[5005],E=1;
vector<int> v[5005];
const int mod=998244353;
int pow_fast(int a,int b){
	int ans=1;
	while(b){
		if(b&1) ans=(ans*a)%mod;
		b>>=1,a=(a*a)%mod; 
	}
	return ans;
}
void dfs(int x,int fa){
	Fa[x]=fa,Son[x]=0;
	for(int y:v[x]){
		if(y==fa) continue;
		dfs(y,x),Son[x]++;
	}
} 
void calc(int x){
	int sum=0,p=0;
	for(int y:v[x]){
		if(y==Fa[x]) continue;
		cnt[y]=cnt[x]+(vis[y]==0),calc(y),sum=(sum+len[y])%mod;
		if(vis[y]) p=y,len[x]=len[y]+1;
	}
	if(!Son[x]) len[x]=1;
	else E=((E*pow_fast(sum,mod-2)%mod)*len[p])%mod;
}
void Dfs(int x){
	if(x>n){
		E=1,calc(1);
		for(int i=1;i<=n;i++) ans=(ans+(E*cnt[i])%mod)%mod;
		return;
	}
	if(!Son[x]) Dfs(x+1);
	else{
		for(int y:v[x]){
			if(y==Fa[x]) continue;
			vis[y]=1,Dfs(x+1),vis[y]=0;
		} 
	}
}
void solve(){
	scanf("%lld",&n),ans=0;
	for(int i=1;i<=n;i++) v[i].clear();
	for(int i=1,x,y;i<n;i++)
		scanf("%lld%lld",&x,&y),v[x].push_back(y),v[y].push_back(x);
	dfs(1,-1),Dfs(1);
	printf("%lld\n",ans);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--) solve(); 
	return 0;
}
