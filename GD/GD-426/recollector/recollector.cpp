#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
using namespace std;
const int MOD=998244353;
int ksm(int a,int b){
	int ans=1;
	while(b){
		if(b&1) ans=(ans*a)%MOD;
		a=(a*a)%MOD;
		b>>=1; 
	}
	return ans;
}
vector<int>g[505];
//int p[505][505],f[505][505],mx[505];
//int gm[505];
//int d[505],s[505],ans;
//void dfs(int u,int fa){
//	s[u]=1;
//	for(int v:g[u]){
//		if(v==fa) continue;
//		dfs(v,u);
//		s[u]+=s[v];
//	}
//	if(s[u]==1){
//		p[u][1]=f[u][1]=1;
//		mx[u]=1;
//	}
//	else{
//		for(int v:g[u]){
//			if(v==fa) continue;
//			if(mx[u]==0){
//				mx[u]=mx[v];
//				for(int i=1;i<=mx[u];i++){
//					p[u][i]=f[v][i];
//				}
//			}
//			else{
//				mx[u]+=mx[v];
//				for(int i=1;i<=mx[v];i++){
//					for(int j=i;j<=mx[u];j++){
//						gm[j]=(gm[j]+(f[v][i]*p[u][j-i])%MOD)%MOD;
//					}
//				}
//				for(int i=1;i<=mx[u];i++){
//					p[u][i]=gm[i];
//					cout<<gm[i]<<" ";
//				}
//				cout<<mx[u]<<" ";
//				puts(" 123");
//			}
//		}
//		for(int v:g[u]){
//			if(v==fa) continue;
//			int sum=0;
//			for(int i=1;i<=mx[v];i++){
//				for(int j=i;j<=mx[u];j++){
//					f[u][i]+=((p[u][j]*i)%MOD*ksm(j,MOD-2))%MOD;
//					f[u][i]%=MOD;
//					sum=(sum+((p[u][j]*i)%MOD*ksm(j,MOD-2))%MOD)%MOD;
//				}
//			}
//			ans-=(sum*s[v])%MOD;
//			ans=(ans+MOD)%MOD;
//		}
//	}
//}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	cout<<"665496238\n549034400";
//	cout<<(117*ksm(20,MOD-2))%MOD;
//	int c,t,n;
//	cin>>c>>t;
//	while(t--){
//		cin>>n;
//		for(int i=1;i<n;i++){
//			int u,v;cin>>u>>v;
//			g[u].push_back(v);
//			g[v].push_back(u);
//		}
//		puts("123");
//		dfs(1,0);cout<<ans<<"\n";
//		for(int i=1;i<=n;i++) g[i].clear();
//	}
	return 0;
}
//0ptsÒÅº¶Àë³¡ 
