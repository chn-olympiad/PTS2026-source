#include "bits/stdc++.h"
#define f(i ,m ,n ,x) for (int i = (m) ,i##END = (n) ; i <= i##END ; i += (x))

const int N = 5025 ,mod = 998244353 ;
int inv[N] ,head[N] ,tot ,n ,dep[N] ,maxdep[N] ,son[N] ,ans ,siz[N] ;
int mindep[N] ,dp[N][N] ,g[N] ,tmp[N] ; bool islf[N] ,vis[N] ;
struct Edge { int to ,nxt ;} e[N << 1] ;
std :: basic_string < std :: pair < int ,int > > lf[N] ;

int main (void) {
	freopen ("recollector.in" ,"r" ,stdin) ;
	freopen ("recollector.out" ,"w" ,stdout) ;
	std :: ios :: sync_with_stdio (false) ,
	std :: cin.tie (nullptr) ,std :: cout.tie (nullptr) ;
	
	auto Qpow = [] (int bs ,int p = mod - 2) -> int {
		int ans = 1 ;
		for (; p ; p >>= 1 ,bs = 1ll * bs * bs % mod)
			(p & 1) && (ans = 1ll * ans * bs % mod) ;
		return ans ;
	} ;
	
	auto Add = [] (int u ,int v) -> void 
	{ return e[++tot] = (Edge){v ,head[u]} ,head[u] = tot ,void () ;} ;
	
	auto Pre = [] (auto &&self ,int cur ,int dad) -> void {
		dep[cur] = maxdep[cur] = dep[dad] + 1 ,mindep[cur] = 0x7f7f7f7f ,siz[cur] = 1 ;
		int cnt = 0 ; for (int i = head[cur] ; i ; i = e[i].nxt) {
			int nex = e[i].to ;
			if (nex == dad) continue ;
			cnt++ ,self (self ,nex ,cur) ;
			maxdep[cur] = std :: max (maxdep[cur] ,maxdep[nex]) ,
			mindep[cur] = std :: min (mindep[cur] ,mindep[nex]) ; 
			siz[cur] += siz[nex] ;
		} if (!cnt) mindep[cur] = dep[cur] ,islf[cur] = true ;
	} ;
	
	auto Solve = [] (auto &&self ,int cur ,int dad) -> void {
		if (islf[cur]) return lf[cur] += std :: make_pair (cur ,1) ,dp[cur][1] = 1 ,void () ;
		
		int cnt = 0 ; for (int i = head[cur] ; i ; i = e[i].nxt) {
			int nex = e[i].to ;
			if (nex == dad) continue ;
			self (self ,nex ,cur) ;
		} for (int i = head[cur] ; i ; i = e[i].nxt) {
			int nex = e[i].to ;
			if (nex == dad) continue ;
			son[++cnt] = nex ;
		} 
		
//		std :: cerr << "lzk " << cur << '\n' ;
//		f (i ,1 ,cnt ,1) std :: cerr << son[i] << " \n"[i == cnt] ;
		
		f (i ,1 ,cnt ,1) {
			int min = 0 ,max = 0 ;
			//if (cur == 2) std :: cerr << "lzk " << son[i] << '\n' ;
			g[0] = 1 ;
			f (j ,1 ,cnt ,1) {
				if (j == i) continue ;
				f (k ,min ,max ,1) tmp[k] = g[k] ,g[k] = 0 ;
//				if (cur == 2) {
//					std :: cerr << "mm " << min << ' ' << max << '\n' ;
//					f (k ,min ,max ,1) std :: cerr << tmp[k] << " \n"[k == max] ;
//				}
				int nex = son[j] ;
				for (auto lef : lf[nex]) {
					int leaf = lef.first ;
					int dis = dep[leaf] - dep[nex] + 1 ;
					if (vis[dis]) continue ;
					vis[dis] = true ;
					f (k ,min ,max ,1) g[k + dis] = (1ll * g[k + dis] + 1ll * tmp[k] * dp[nex][dis] % mod) % mod ;
					//if (cur == 2) std :: cerr << g[1] << '\n' ;
				} for (auto lef : lf[nex]) {
					int leaf = lef.first ;
					vis[dep[leaf] - dep[nex] + 1] = false ;
				} min += mindep[nex] - dep[nex] + 1 ,max += maxdep[nex] - dep[nex] + 1 ;
				//if (cur == 2) std :: cerr << "son : " << nex << '\n' ;
			}
			
			//if (cur == 2) std :: cerr << min << ' ' << max << '\n' ;
			int nex = son[i] ,sig = 0 ;
			for (auto lef : lf[nex]) {
				int leaf = lef.first ,p = lef.second ,sum = 0 ;
				int dis = dep[leaf] - dep[nex] + 1 ;
				f (k ,min ,max ,1) {
					int zzz = 1ll * p * g[k] % mod * dis % mod * inv[dis + k] % mod ;
					sum = (1ll * sum + 1ll * zzz) % mod ;
				}
				//if (cur == 2) std :: cerr << dis << ' ' << sum << '\n' ;
				dp[cur][dis + 1] = (1ll * dp[cur][dis + 1] + 1ll * sum) % mod ;
				sig = (sig + sum) % mod ;
				lf[cur] += std :: make_pair (leaf ,sum) ;
			} //std :: cerr << nex << ' ' << mod - sig << ' ' << siz[nex] << '\n' ; 
			ans = (1ll * ans + 1ll * ((mod - sig + 1) % mod) * siz[nex] % mod) % mod ;
			
			f (j ,min ,max ,1) g[j] = 0 ;		
		} 
	} ;
	
	f (i ,1 ,N - 25 ,1) inv[i] = Qpow (i) ;
	
	int c ,T ; std :: cin >> c >> T ; while (T --> 0) {
		std :: cin >> n ;
		f (i ,1 ,n - 1 ,1) 
		{ int u ,v ; std :: cin >> u >> v ; Add (u ,v) ,Add (v ,u) ;}
		Pre (Pre ,1 ,0) ;
		//f (i ,1 ,n ,1) std :: cerr << islf[i] << '\n' ;
		
		Solve (Solve ,1 ,0) ;
		//std :: cerr << dp[2][2] << '\n' ;
		std :: cout << ans << '\n' ;
		
		f (i ,1 ,n ,1) lf[i].clear () ,islf[i] = false ,head[i] = 0 ;
		f (i ,1 ,n ,1) __builtin_memset (dp[i] ,0 ,sizeof dp[i]) ;
		__builtin_memset (g ,0 ,sizeof g) ,
		__builtin_memset (tmp ,0 ,sizeof tmp) ,tot = ans = 0 ,
		__builtin_memset (son ,0 ,sizeof son) ;
	}
	return 0 ;
}
