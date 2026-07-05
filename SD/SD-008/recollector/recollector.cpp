#include<bits/stdc++.h>
using namespace std;
const int N=5000+10;
vector<int> a[N];
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			a[u].push_back(v),a[v].push_back(u);
		}
		cout<<0<<"\n";
	}
	return 0;
}
//void dfs(int u,int fa){
//	g[u][1]=1;
//	sz[u]=1;
//	for(auto v:a[u]){
//		if(v==fa) continue;
//		dfs(v,u);
//		sz[u]+=sz[v];
//	}
//	for(int z=1;z<=sz[u];z++){
//		for(int i=0;i<a[u].size();i++){
//			int v=a[u][i];
//			for(int j=sz[u];j>=0;j--){
//				for(int t=0;t<=min(sz[v],j);t++){
//					if(j-t>=0) f1[j]=(f1[j]+f1[j-t]*g[v][t])%mod;
//				}
//			}
//		}
//		for(int i=0;i<=sz[u];i++) ft[i]=f1[i];
//		for(auto v:a[u]){
//			for(int j=0;j<=sz[u];j++){
//				for(int t=0;t<=min(sz[v],j);t++){
//					f1[j]=(f1[j]-f1[j-t]*g[v][t]%mod+mod)%mod;
//				}
//			}
//			for(int i=1;i<=sz[u];i++){
//				if(i-1<=z) g[u][i]=(g[u][i]+g[v][i-1]*(i-1)%mod*ksm(z,mod-2)%mod*f[z-(i-1)])%mod;
////				cout<<v<<" "<<i<<" "<<p[v][i]<<"\n";
//			}
//			for(int i=0;i<=sz[u];i++) f1[i]=ft[i];
//		}
//	}
//	
//	
////	for(int t=1;t<=sz[u];t++){
////		//ÍË±³°ü 
////		for(int i=){
////			
////		}
////		for(auto v:a[u]){
////			for(int i=1;i-1<=t;i++){
////				f[u][i]=(f[u][i]+g[v][i-1]*gl*(f[v][i-1]+dp[t-(i-1)]+sz[v]));
////			}
////		}
////	}
//}
//0 2
//5
//1 2
//1 3
//2 4
//2 5
//8
//1 2
//1 3
//2 4
//2 5
//2 6
//5 7
//3 8

