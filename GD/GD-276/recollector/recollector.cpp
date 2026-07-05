/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e3+7,mod=998244353;
int T,c,n,m,u,v,idx,head[N],to[N*2],last[N*2];
ll dp[N][N],sum[N][N],f[N],sz[N],ans,z[N*2];
vector<int> d;
ll f_pow(ll a,ll b){
	ll w=a,ans=1;
	while(b){
		if(b&1) ans*=w,ans%=mod;
		w*=w,w%=mod,b>>=1;
	}
	return ans;
}
ll inv(ll k){
	return f_pow(k,mod-2);
}
void add(int u,int v){
	++idx;
	to[idx]=v,last[idx]=head[u],head[u]=idx;
}
void insert(int u,int v,int k){
	for(int i=k;i>=0;i--){
		for(int j=sz[v];j>=1;j--){
			dp[u][i+j]+=dp[u][i]*sum[v][j]%mod;
			dp[u][i+j]%=mod;
		}
		dp[u][i]=0;
	} 
}
void func(int l,int r,int k,int u){
	if(l==r){
		for(ll j=sz[d[l]]+1;j>=2;j--){
			for(int k=sz[u]-sz[d[l]];k>=0;k--){
				ll tmp=((dp[u][k]*sum[d[l]][j-1]%mod)
				*(j-1)%mod)*z[j-1+k]%mod;
				sum[u][j]+=tmp;
				sum[u][j]%=mod;
				ans+=(sz[u]-sz[d[l]]-1)*tmp%mod,ans%=mod;
			}
		}
		return;
	}
	int mid=l+r>>1;
	int tmp=k;
	vector<ll> v;
	for(int i=0;i<=k;i++) v.push_back(dp[u][i]);
	for(int i=l;i<=mid;i++){
		insert(u,d[i],k),k+=sz[d[i]];
	}
	func(mid+1,r,k,u);
	for(int i=0;i<=k;i++) dp[u][i]=(i<=tmp?v[i]:0);
	k=tmp;
	for(int i=mid+1;i<=r;i++){
		insert(u,d[i],k),k+=sz[d[i]];
	}
	func(l,mid,k,u);
	for(int i=0;i<=k;i++) dp[u][i]=(i<=tmp?v[i]:0);
	k=tmp;
}
void dfs(int u,int fa){
	sz[u]=1;
	for(int i=head[u];i;i=last[i]){
		if(to[i]==fa) continue;
		dfs(to[i],u);
		sz[u]+=sz[to[i]];
	}
	dp[u][0]=1;
	d.clear();
	for(int i=head[u];i;i=last[i]){
		if(to[i]==fa) continue;
		d.push_back(to[i]);
	}
	if(d.size()) func(0,d.size()-1,0,u);
	if(!last[head[u]]) sum[u][1]=1;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	for(int i=0;i<2*N;i++) z[i]=inv(i);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++) cin>>u>>v,add(u,v),add(v,u);
		dfs(1,0);
		cout<<ans<<'\n',ans=0;
		for(int i=1;i<=n;i++){
			for(int j=0;j<=sz[i];j++) dp[i][j]=sum[i][j]=0;
			sz[i]=head[i]=0;
		}
		for(int i=1;i<=idx;i++) to[i]=last[i]=0;
		idx=0,d.clear();
	}
	return 0;
}
