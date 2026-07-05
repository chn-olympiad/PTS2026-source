#include<bits/stdc++.h>
using namespace std;
int n,dp1[5009][5009],ans,s[10009],ni[10009],deg[5009],fsz[5009],bh[5009],dp2[5009][5009],inv[10009],g[5009],g2[5009],g3[5009],g4[5009],f2[5009][5009],f[5009][5009];//点v,根节点链长x的几率及贡献 
vector<int>e[5009];
unsigned mxdep[5009];
const int mod = 998244353;
void srh(int v,int fa){
	for(unsigned i = 0; i < e[v].size(); i ++){
		if(e[v][i] == fa){
			swap(e[v][i],e[v][e[v].size() - 1]);
			e[v].pop_back();
			break; 
		}
	}
	if(e[v].size() == 0){
		dp1[v][0] = 1;
		dp2[v][0] = 0;
		//dp3[v][0] = 0;
	}
	else{
		//dp3[v][0] = 0;
		for(unsigned i = 0; i < e[v].size(); i ++){
			srh(e[v][i],v);
		}
		unsigned sum = 0,sum2 = 0;
		sort(e[v].begin(),e[v].end(),[](int x,int y){return mxdep[x] < mxdep[y];});
		unsigned las = e[v].size() - 1;
		int u;
		f[0][0] = 1,f2[0][0] = 0;
		for(unsigned i = 0; i < las; i ++){
			u = e[v][i];
			for(unsigned j = 0; j <= sum + mxdep[u] + 1; j ++)
				f[i + 1][j] = f2[i + 1][j] = 0;
			for(unsigned j = 0; j <= sum; j ++){
				for(unsigned k = 0; k <= mxdep[u]; k ++){
					f[i + 1][j + k + 1] = (f[i + 1][k + j + 1] + 1ll * f[i][j] * dp1[u][k] % mod) % mod;
					f2[i + 1][j + k + 1] = (f2[i + 1][j + k + 1] + 1ll * (1ll * f2[i][j] * dp1[u][k] % mod + 1ll * f[i][j] * dp2[u][k] % mod) % mod) % mod;
				}
			}
			//for(unsigned j = 0; j <= sum + mxdep[u] + 1; j ++)
			//	printf("%d %d\n",f[i + 1][j],f2[i + 1][j]);
			sum = sum + mxdep[u] + 1;
			fsz[v] += fsz[u];
		}
		u = e[v][las];
		mxdep[v] = mxdep[u] + 1;
		for(unsigned i = 0; i <= mxdep[v]; i ++)
			dp1[v][i] = dp2[v][i] = 0;
		sum = sum + mxdep[u] + 1;
		fsz[v] += fsz[u];
		g[0] = 1;
		g2[0] = 0;
		for(unsigned i = las; i <= las; i --){
			u = e[v][i];
			sum = sum - mxdep[u] - 1;
			for(unsigned j = 0; j <= sum + sum2; j ++)
				g3[j] = g4[j] = 0;
			for(unsigned j = 0; j <= sum; j ++){
				for(unsigned k = 0; k <= sum2; k ++){
					g3[j + k] = (g3[j + k] + 1ll * f[i][j] * g[k] % mod) % mod;
					g4[j + k] = (g4[j + k] + 1ll * f[i][j] * g2[k] % mod) % mod;
					g4[j + k] = (g4[j + k] + 1ll * f2[i][j] * g[k] % mod) % mod;
				}
			}
		//	printf(" %d\n",sum + sum2);
		//	for(unsigned j = 0; j <= sum + sum2; j ++)
		//		printf(" %d %d\n",g3[j],g4[j]);
			for(unsigned j = 0; j <= sum + sum2; j ++){
				for(unsigned k = 0; k <= mxdep[u]; k ++){
					dp1[v][k + 1] = (dp1[v][k + 1] + 1ll * g3[j] * dp1[u][k] % mod * inv[j + k + 1] % mod * (k + 1) % mod) % mod;
					dp2[v][k + 1] = (dp2[v][k + 1] + 1ll * (1ll * g4[j] * dp1[u][k] % mod + 1ll * g3[j] * dp2[u][k] % mod) % mod * inv[j + k + 1] % mod * (k + 1) % mod) % mod;
					dp2[v][k + 1] = (dp2[v][k + 1] + 1ll * g3[j] * dp1[u][k] % mod * inv[j + k + 1] % mod * (k + 1) % mod * fsz[u] % mod) % mod;
			//		printf("%d\n",fsz[u]);
				}
			}
		//	for(unsigned j = 0; j <= mxdep[u]; j ++){
		//		printf("%d %d %d\n",j + 1,1ll * dp1[v][j + 1] * 3 % mod,1ll * dp2[v][j + 1] * 3 % mod);
		//	}
			for(unsigned j = 0; j <= sum2 + mxdep[u] + 1; j ++)
				g3[j] = g4[j] = 0;
			for(unsigned j = 0; j <= sum2; j ++){
				for(unsigned k = 0; k <= mxdep[u]; k ++){
					g3[j + k + 1] = (g3[k + j + 1] + 1ll * g[j] * dp1[u][k] % mod) % mod;
					g4[j + k + 1] = (g4[j + k + 1] + 1ll * (1ll * g2[j] * dp1[u][k] % mod + 1ll * g[j] * dp2[u][k] % mod) % mod) % mod;
				}
			}
			for(unsigned j = 0; j <= sum2 + mxdep[u] + 1; j ++)
				g[j] = g3[j], g2[j] = g4[j];
			sum2 = sum2 + mxdep[u] + 1;
		}
	}
	fsz[v] ++;
	ans = (ans + fsz[v]) % mod;
//	for(unsigned i = 0; i <= mxdep[v]; i ++)
	//	printf("%d %d %d %d\n",v,i,dp1[v][i],dp2[v][i]);
}
int main(){
	//cerr << 5009 * 5009 * 13 << endl;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	s[0] = s[1] = ni[0] = ni[1] = inv[1] = 1;
	for(int i = 2; i <= 10001; i ++){
		inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
		s[i] = 1ll * s[i - 1] * i % mod;
		ni[i] = 1ll * ni[i - 1] * inv[i] % mod;
	}
	int c,t;
	scanf("%d %d",&c,&t);
	while(t--){
		ans = 0;
		scanf("%d",&n);
		for(int i = 1; i <= n; i ++)
			e[i].clear(),mxdep[i] = 0,fsz[i] = 0;
		for(int i = 1; i < n; i ++){
			int u,v;
			scanf("%d %d",&u,&v);
			e[u].emplace_back(v);
			e[v].emplace_back(u);
		}
		srh(1,0);
		ans = (mod + ans - n) % mod;
		for(unsigned i = 0; i <= mxdep[1]; i ++)
			ans = (mod + ans - dp2[1][i]) % mod;
		printf("%d\n",ans);
	}
}
