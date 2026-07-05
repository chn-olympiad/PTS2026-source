#include <bits/stdc++.h>
#define int long long

using namespace std ;

inline int read()
{
	int x = 0 , f = 1 ; char ch = 0 ;
	while(ch < '0' || ch > '9'){if(ch == '-') f = -1 ; ch = getchar() ;}
	while(ch >= '0' && ch <= '9'){x = (x << 3) + (x << 1) + (ch ^ 48) ; ch = getchar() ;}
	return x * f ;
}

const int N = 5010 , mod = 998244353 , M = 1e6 + 10 ;

int e[N << 1] , ne[N << 1] , idx , n ,  inv[M] , h[N] , siz[N] , f[N] , ans ;
vector<int> sn[N] ;

inline void init()
{
	inv[1] = 1 ;
	for(int i = 2 ; i < M ; i ++ ) inv[i] = inv[mod % i] * (mod - mod / i) % mod ;
}

inline int qpow(int a , int b)
{
	int res = 1 ;
//	cout << a << "      "  << b << endl ;
	while(b)
	{
		if(b & 1) res = res * a % mod ;
		b >>= 1 ;
//		cout << a << endl ;
		a = a * a % mod ;
	}
//	cout << a << " " << b << " " << res << "    " << mod << endl ;
	return res % mod ;
}

inline void add(int u , int v)
{
	e[++idx] = v , ne[idx] = h[u] , h[u] = idx ;
}

inline void dfs(int u , int fa)
{
//	cout << u << endl ;
	siz[u] = f[u] = 1 ;
	int sum = 0 ;
	for(int i = h[u] ; ~i ; i = ne[i])
	{
		if(e[i] == fa) continue ;
		dfs(e[i] , u) ;
		siz[u] += siz[e[i]] ;
		sum = (sum + f[e[i]]) % mod ;
	}
//	cout << sum << endl ;
	for(int i = h[u] ; ~i ; i = ne[i])
	{
		if(e[i] == fa) continue ;
//		cout << sum << " " << f[e[i]] << " " << qpow(sum , mod - 2) << " " << siz[e[i]] << endl ;
		ans = (ans + siz[e[i]] * (sum - f[e[i]] + mod) % mod * qpow(sum , mod - 2) % mod + mod) % mod ;
//		cout << ans << endl ;
		f[u] = (f[u] + f[e[i]] * f[e[i]] % mod * qpow(sum , mod - 2) % mod) % mod ;
	}
//	cout << "f[" << u << "]=" << f[u] << endl ;
}

inline void solve()
{
	idx = 0 ;
	memset(h , -1 , sizeof h) ;
	bool flag = true ;
	n = read() ;
	for(int i = 1 ; i < n ; i ++) 
	{
		int u = read() , v = read() ;
		if(u != i || v != i + 1) flag = false ;
		add(u , v) , add(v , u) ;
	}	
	if(flag) 
	{
		puts("0") ;
		return ;
	}
	dfs(1 , 0) ;
	printf("%lld\n" , ans % mod) ;
}

signed main()
{
	freopen("recollector.in" , "r" , stdin) ;
	freopen("recollector.out" , "w" , stdout) ;
	int c = read() , T = read() ;
	init() ;
	while(T -- ) solve() ;
	return 0 ;
 } 