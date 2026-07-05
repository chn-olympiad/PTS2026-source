#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;++i)
const int N=5010,mod=998244353;
vector<int> e[N];
inline int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
int dp[N][N],dep[N],n;
int inv[N],sz[N];
int f[N][N],c[N][N];
int f2[N],c2[N];
void sch(int u,int fa){
	sz[u]=1;
	for(int v:e[u]){
		if(v==fa) continue;
		sch(v,u);
		sz[u]+=sz[v];
	}
}
int ans=0;
void dfs(int u,int fa){
	dep[u]=1,dep[u]=1;
	if(fa!=0&&(int)e[u].size()==1){
		dp[u][1]=1;
		return ;
	}	
	for(int v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
	
	int tot=0,ls=1;
	c[0][1]=1,c2[0]=1;
	int ti=0;
	for(int v:e[u]){
		if(v==fa) continue;
		++ti;
		rep(i,0,tot){
			int sum=0;
			rep(j,1,ls) sum=(sum+c[i][j])%mod;
//			if(i==0&&ti==2) cout<<v<<" "<<sum<<" DEPDE\n";
			rep(k,1,dep[v]){
				f[i+k][k]=(f[i+k][k]+k*inv[i+k]%mod*dp[v][k]%mod*sum)%mod;
				rep(j,1,ls){
					f[i+k][j]=(f[i+k][j]+c[i][j]*i%mod*inv[i+k]%mod*dp[v][k])%mod;
				}
			}
		}
		rep(i,0,tot){
			int sum=0;
			rep(j,1,ls) sum=(sum+c[i][j])%mod;
			rep(k,1,dep[v]){
				f2[i+k]=(f2[i+k]+i*inv[i+k]%mod*dp[v][k]%mod*c2[i]+k*inv[i+k]%mod*dp[v][k]%mod*(sz[u]-sz[v]-1)%mod*sum%mod)%mod;
//				if(c2[i]!=0&&dp[v][k]!=0){
//					if(u==2&&ti==2) cout<<i<<" "<<k<<" "<<k*inv[i+k]%mod*dp[v][k]%mod*(sz[u]-sz[v]-1)%mod*sum%mod<<"\n";
//					f2[i+k]=(f2[i+k]+k*inv[i+k]%mod*dp[v][k]%mod*(sz[u]-sz[v]-1)%mod)%mod;
//					f2[i+k]=(f2[i+k]+c2[i]*i%mod*inv[i+k]%mod*dp[v][k])%mod;
//				}
			}
		}
		dep[u]=max(dep[u],dep[v]+1),ls=max(ls,dep[v]),tot+=dep[v];
//		if(u==2){
//			rep(i,0,tot){
//				rep(j,1,ls)  cout<<f[i][j]<<" ";
//				cout<<"\n";
//			}
//			cout<<"dep\n";
//		}
		rep(i,0,tot) rep(j,0,ls) c[i][j]=f[i][j],f[i][j]=0;
		rep(i,0,tot) c2[i]=f2[i],f2[i]=0;
//		if(u==2){
//			rep(i,1,sz[u]) cout<<c2[i]<<" ";
//			cout<<"depdepdep\n";
//		}
	}
	int res=0;
	rep(i,1,sz[u]){
		rep(j,1,dep[u]){
			dp[u][j]=(dp[u][j]+c[i][j-1])%mod;
		}
		res=(res+c2[i])%mod;
	}
//	if(u==2) cout<<res<<"\n";
//	if(u==2){
//		rep(i,1,sz[u]) cout<<c2[i]<<" ";
//		cout<<"depdep\n";
//	}
	ans=(ans+res)%mod;
//	cout<<u<<" "<<dep[u]<<" "<<res<<"\n";
//	rep(j,1,dep[u]) cout<<dp[u][j]<<" ";
//	cout<<"\n";
}
void solve(){
	cin>>n;
	rep(i,1,n) e[i].clear();
	rep(i,1,n) rep(j,1,n) dp[i][j]=0; 
	rep(i,1,n-1){
		int x,y;
		cin>>x>>y;
		e[x].push_back(y),e[y].push_back(x);
	}
	ans=0;
	sch(1,0);
	dfs(1,0);
	cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	freopen("1.out","w",stdout);
	ios::sync_with_stdio(false);
	rep(i,1,N-5) inv[i]=qpow(i,mod-2); 
//	cout<<inv[1]<<" "<<inv[2]<<" "<<inv[3]<<"\n"; 
//	cout<<inv[2]*5%mod<<"\n";
	int c,t;
	cin>>c>>t;
	while(t--) solve();	
	return 0;
}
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
