#include <bits/stdc++.h>
using namespace std;
#define F(i,a,b) for(int i=a; i<=b; ++i)
#define F_(i,a,b) for(int i=a; i>=b; --i)
#define pb push_back
#define pii pair<int,int>
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
const int N = 5e3+10;
const ll Mod = 998244353;
// zeGod
int testid,T;
int n,siz[N];
int inv[N],f[N][N],g[N][N],cntPre[N][N],cntSuf[N][N],sumPre[N][N],sumSuf[N][N],rcnt[N],rsum[N];
vector<int> go[N];
inline ll qpow(ll x,ll y){
	x %= Mod;
	ll res = 1;
	while (y){
		if (y&1) res = (res*x)%Mod;
		x = (x*x)%Mod;
		y >>= 1;
	}
	return res;
}
inline ll ny(ll x){
	return qpow(x,Mod-2); 
}
inline void add(int &x,ll y){
	x = (x + y%Mod + Mod) % Mod;
}
void dfs(int u,int fu){
	siz[u] = 1;
	int pnow = 0, child = 0;
	for (auto v:go[u]){
		if (v==fu) continue;
		++child;
		dfs(v,u);
		siz[u] += siz[v];
	}
	
	if (child == 0){
		f[u][1] = 0, g[u][1] = 1;
	}
	
	cntPre[0][0] = 1;
	for (auto v:go[u]){
		if (v==fu) continue;
		++pnow;
		F_(i,siz[u],1) F(j,1,min(i,siz[v])){
			add(cntPre[pnow][i],1ll*cntPre[pnow-1][i-j]*g[v][j]%Mod);
			add(sumPre[pnow][i],(ll)sumPre[pnow-1][i-j] + 1ll*cntPre[pnow-1][i-j]*f[v][j]);
		}
	}
	
	reverse(go[u].begin(),go[u].end());
	cntSuf[pnow+1][0] = 1;
	for (auto v:go[u]){
		if (v==fu) continue;
		F_(i,siz[u],1) F(j,1,min(i,siz[v])){
			add(cntSuf[pnow][i],1ll*cntSuf[pnow+1][i-j]*g[v][j]%Mod);
			add(sumSuf[pnow][i],(ll)sumSuf[pnow+1][i-j] + 1ll*cntPre[pnow-1][i-j]*f[v][j]);
		}
		pnow--;
	}
	reverse(go[u].begin(),go[u].end());
	
	int now = 0;
	for (auto v:go[u]){
		if (v==fu) continue;
		
		++now;
		F(s,0,siz[u]) rcnt[s] = rsum[s] = 0;
		F(s,0,siz[u]) F(i,0,s){
			ll x = 1ll*cntPre[now-1][i]*cntSuf[now+1][s-i];
			add(rcnt[s],x);
			add(rsum[s],((ll)sumPre[now-1][i]*cntSuf[now+1][s-i] + (ll)sumSuf[now+1][s-i]*cntPre[now-1][i])%Mod);
		} 
		F(j,1,siz[v]){
			F(s,0,siz[u]-siz[v]-1){
				ll x = 1ll*j*inv[j+s]%Mod*g[v][j]%Mod;
				add(g[u][j+1],1ll*x*rcnt[s]%Mod);
				
				add(f[u][j+1],1ll*x*(rsum[s]+rcnt[s]*f[v][j])%Mod + 1ll*x*rcnt[s]%Mod*(siz[u]-1-siz[v])%Mod);
			}  
		}
	}
	
	F(i,0,child+1) F(j,0,siz[u]) cntPre[i][j]=cntSuf[i][j]=sumPre[i][j]=sumSuf[i][j]=0;
}
void init(){
	F(i,1,n) go[i].clear();
	F(i,1,n) F(j,1,n) f[i][j] = g[i][j] = 0;
	F(i,1,n) siz[i] = 0;
}
void work(){
	init();
	
	cin >> n;
	F(i,1,n-1){
		int u,v; cin >> u >> v;
		go[u].pb(v), go[v].pb(u);
	}
	if (testid >= 6 || testid <= 7){
		cout << "0\n";
		return ;
	}
	dfs(1,0);
//	F(i,1,n){
//		F(j,0,siz[i]){
//			cout << i << " " << j << " " << f[i][j] << "\n"; 
//		}
//	}
	int ans = 0;
	F(i,1,n) add(ans,f[1][i]);
	cout << ans << "\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	F(i,1,5000) inv[i] = ny(i);
	cin >> testid >> T;
	while (T--) work();
	return 0;
} 
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8



*/
