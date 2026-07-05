#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);i++)
#define for2(i,a,b) for(int i=(a);i<(b);i++)
#define for3(i,a,b) for(int i=(a);i>=(b);i--)
#define for4(i,a) for(auto i:(a))
#define puba push_back
#define pii pair<int,int>
#define mem(a,b) memset((a),(b),sizeof((a)))
#define ll long long
using namespace std;
const int N=5005,mod=998244353;
int T,n,x,y,siz[N],dp[N][N],p[N],inv[N],ans;
vector<int>v1[N],v[N];
int qpow(int x,int p){
	int ans=1;
	while(p){
		if(p&1) ans=(ll)ans*x%mod;
		x=(ll)x*x%mod;
		p=p>>1;
	}
	return ans;
}
void dfs1(int u,int from){
	for4(to,v1[u]){
		if(to==from) continue;
		dfs1(to,u);
		v[u].puba(to);
		siz[u]=max(siz[u],siz[to]);
	}
	siz[u]++;
}
int sum[20][2][N];
void update(int l,int r,int u,int dep,int s){
	if(l==r){
		int to=v[u][l];
		for1(i,2,siz[u]){
			if(!dp[to][i-1]) continue;
			for1(j,0,s){
				if(!sum[dep][j]) continue;
				int x=(ll)dp[to][i-1]*(ll)sum[dep][0][j]%mod*(ll)(i-1)%mod*(ll)inv[j+i-1]%mod;
				dp[u][i]+=x;
				p[to]+=x;
				if(dp[u][i]>=mod) dp[u][i]-=mod;
				if(p[to]>=mod) p[to]-=mod;
			}
		}
		return;
	}
	int mid=(l+r)>>1;
	int ls=s,rs=s;
	
	for1(i,0,s) sum[dep+1][0][i]=sum[dep][0][i];
	bool i1=1;
	for1(i,l,mid){
		int to=v[u][i];
		for1(i,0,ls+siz[to]) sum[dep+1][i1][i]=0;
		for1(k,1,siz[to]){
			if(!dp[to][k]) continue;
			for1(j,0,ls){
				sum[dep+1][i1][j+k]+=(ll)sum[dep+1][i1^1][j]*dp[to][k]%mod;
				if(sum[dep+1][i1][j+k]>=mod) sum[dep+1][i1][j+k]-=mod;
			}
		}
		ls+=siz[to];
		i1^=1;
	}
	if(!i1){
		for1(i,0,ls){
			sum[dep+1][0][i]=sum[dep+1][1][i];
		}
	}
	update(mid+1,r,u,dep+1,ls);
	
	for1(i,0,s) sum[dep+1][0][i]=sum[dep][0][i];
	i1=1;
	for1(i,mid+1,r){
		int to=v[u][i];
		for1(i,0,rs+siz[to]) sum[dep+1][i1][i]=0;
		for1(k,1,siz[to]){
			if(!dp[to][k]) continue;
			for1(j,0,rs){
				sum[dep+1][i1][j+k]+=(ll)sum[dep+1][i1^1][j]*dp[to][k]%mod;
				if(sum[dep+1][i1][j+k]>=mod) sum[dep+1][i1][j+k]-=mod;
			}
		}
		rs+=siz[to];
		i1^=1;
	}
	if(!i1){
		for1(i,0,rs){
			sum[dep+1][0][i]=sum[dep+1][1][i];
		}
	}
	update(l,mid,u,dep+1,rs);
}
void dfs(int u){
	int vsiz=v[u].size();
	if(!vsiz){
		dp[u][1]=1;
		return;
	}
	for4(to,v[u]) dfs(to);
	
	sum[0][0][0]=1;
	update(0,vsiz-1,u,0,0);
}
void dfs2(int u,int tot){
	ans=(ans+tot)%mod;
	for4(to,v[u]) dfs2(to,(tot+mod+1-p[to])%mod);
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>x>>T;
	for1(i,1,5001) inv[i]=qpow(i,mod-2);
	while(T--){
		cin>>n;
		
		ans=0;
		
		for1(i,1,n){
			p[i]=siz[i]=0;
			for1(j,0,n) dp[i][j]=0;
		}
		for1(i,1,n) v[i].clear(),v1[i].clear();
		
		for2(i,1,n){
			cin>>x>>y;
			v1[x].puba(y);
			v1[y].puba(x);
		}
		dfs1(1,0);
		dfs(1);
		dfs2(1,0);
		cout<<ans<<"\n";
	}
	
	return 0;
}/*
11:55
*/
