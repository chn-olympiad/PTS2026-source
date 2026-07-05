#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
template<class T>void Max(T &x,T y) { if (y>x) x=y; }
const int mod=998244353;
inline void adm(int &x,int y) { x+=y; if (x>=mod) x-=mod; }
const int N=5010;
int inv[N]; int n;
int h[N],e[N<<1],ne[N<<1],idx;
void add(int u,int v) { e[idx]=v,ne[idx]=h[u],h[u]=idx++; }
int sz[N],mxd[N],f[N][N]; 
int g[N], tg[N];
int ans;

void dfs(int u,int fat)
{
	sz[u]=mxd[u]=1; bool leaf=true; int sumd=0;
	for (int _=h[u];_!=-1;_=ne[_])
	{
		int v=e[_]; 
		if (v==fat) continue; 
		dfs(v,u); leaf=false;
		sz[u]+=sz[v]; Max(mxd[u],mxd[v]+1);
		sumd+=mxd[v];
	}
	if (leaf) { f[u][1]=1; return; }
	
	auto roll = [&](int ban)
	{
		int sum=0; for (int i=0;i<=sumd;i++) g[i]=0; g[0]=1; 
		for (int _=h[u];_!=-1;_=ne[_])
		{
			int v=e[_]; if (v==fat || v==ban) continue;
			for (int i=0;i<=sum+mxd[v];i++) tg[i]=0;
			for (int i=0;i<=sum;i++)
				for (int j=1;j<=mxd[v];j++)
					if (g[i]) adm(tg[i+j],(ll)g[i]*f[v][j]%mod);
			for (int i=0;i<=sum+mxd[v];i++) g[i]=tg[i];
			sum+=mxd[v];
		}
	};
	
	for (int i=0;i<=mxd[u];i++) f[u][i]=0;
	//cout << u << " :\n";
	for (int _=h[u];_!=-1;_=ne[_])
	{
		int v=e[_]; if (v==fat) continue;
		
		roll(v); int sum=0; 
		//cout << "roll : " << v << "--->\n";
		//for (int i=0;i<=sz[u]-sz[v];i++) cout << i << " " << g[i] << "\n"; cout << "\n";
		for (int i=1;i<=mxd[v];i++)
		{
			for (int j=0;j<=sumd-mxd[v];j++)
			{
				int res=(ll)f[v][i]*g[j]%mod*i%mod*inv[i+j]%mod;
				//cout << i << " " << j << " " << res << "\n"; 
				adm(f[u][i+1],res); adm(sum,res); 
			}
		}
		adm(ans,1ll*(sz[u]-sz[v]-1)*sum%mod);
	}
	//cout << u << ":\n";
	//for (int i=1;i<=sz[u];i++) cout << i << " " << f[u][i] << "\n";
} 

void work()
{
	cin >> n;
	fill(h+1,h+n+1,-1);idx=0;
	for (int i=1;i<n;i++)
	{
		int u,v; cin >> u >> v;
		add(u,v), add(v,u);
	}
	ans=0; dfs(1,0);
	cout << ans << "\n";
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1; for (int i=2;i<N;i++) inv[i]=(ll)inv[mod%i]*(mod-mod/i)%mod;
	int c,T; cin >> c >> T; while (T--) work();
	return 0;
}

/*

0 1
5
1 2
1 3
2 4
2 5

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

665496238
549034400


*/

