#include "bits/stdc++.h"
#define f(i ,m ,n ,x) for (int i = (m) ,i##END = (n) ; i <= i##END ; i += (x))

const int N = 1e5 + 25 ;
int du[N] ,hson[N] ,siz[N] ,dep[N] ,fa[N] ,top[N] ,head[N] ,tot ;
struct Edge { int to ,nxt ;} e[N << 1] ;

int main (void) {
	freopen ("industry.in" ,"r" ,stdin) ;
	freopen ("industry.out" ,"w" ,stdout) ;
	std :: ios :: sync_with_stdio (false) ,
	std :: cin.tie (nullptr) ,std :: cout.tie (nullptr) ;
	
	int c ; std :: cin >> c ; if (c == 1) {
		int n ; std :: cin >> n ; 
		f (i ,1 ,n - 1 ,1)
		{ int u ,v ; std :: cin >> u >> v ,du[u]++ ,du[v]++ ;}
		
		int rt = 0 ;
		f (i ,1 ,n ,1) if (du[i] > 1) { rt = i ; break ;}
		(!rt) && (rt = 1) ;
		
		int m ; std :: cin >> m ; while (m --> 0) {
			int s ,t ,ox ,oy ,r ;
			std :: cin >> s >> t >> ox >> oy >> r ;
			if (!ox && !oy) {
				if (s == rt) {
					if (t == rt) std :: cout << "1\n" ;
					else std :: cout << (r >= 2 ? "1\n" : "0\n") ;
				} else {
					if (t == s) std :: cout << "1\n" ;
					else if (t == rt) std :: cout << (r >= 2 ? "1\n" : "0\n") ;
					else std :: cout << (r >= 3 ? "1\n" : "0\n") ; 
				}
			} else if (!ox || !oy) {
				if (s == rt) {
					if (t == rt) std :: cout << "1\n" ;
					else std :: cout << 1 + (r >= 2) << '\n' ; 
				} else {
					if (t == s) std :: cout << "1\n" ;
					else if (t == rt) std :: cout << 1 + (r >= 2) << '\n' ;
					else std :: cout << 1 + (r >= 2) + (r >= 3) << '\n' ;
 				}
			} else {
				if (s == rt) {
					if (t == rt) std :: cout << "1\n" ;
					else std :: cout << ((1 + (r >= 2)) << 1) << '\n' ;
				} else {
					if (t == s) std :: cout << "1\n" ;
					else if (t == rt) std :: cout << ((1 + (r >= 2)) << 1) << '\n' ;
					else std :: cout << ((1 + (r >= 2) + (r >= 3)) << 1) + 1 + ((r >= 2) << 1) << '\n' ;
				}
			}
		}
	} else {
		auto Add = [] (int u ,int v) -> void {
			return e[++tot] = (Edge){v ,head[u]} ,head[u] = tot ,void () ;
		} ;
		
		int n ; std :: cin >> n ; f (i ,1 ,n - 1 ,1)
		{ int u ,v ; std :: cin >> u >> v ,Add (u ,v) ,Add (v ,u) ;}
		
		auto Dfs1 = [] (auto &&self ,int cur ,int dad) -> void {
			dep[cur] = dep[fa[cur] = dad] + 1 ;
			siz[cur] = 1 ;
			for (int i = head[cur] ; i ; i = e[i].nxt) {
				int nex = e[i].to ;
				if (nex == dad) continue ;
				self (self ,nex ,cur) ,
				siz[cur] += siz[nex] ;
				if (siz[nex] > siz[hson[cur]]) hson[cur] = nex ;
			}
		} ;
		
		auto Dfs2 = [] (auto &&self ,int cur ,int top) -> void {
			::top[cur] = top ;
			if (hson[cur]) self (self ,hson[cur] ,top) ;
			else return ;
			for (int i = head[cur] ; i ; i = e[i].nxt) {
				int nex = e[i].to ;
				if (nex == fa[cur] || nex == hson[cur]) continue ;
				self (self ,nex ,nex) ;
			}
		} ; Dfs1 (Dfs1 ,1 ,0) ,Dfs2 (Dfs2 ,1 ,1) ;
		
		auto Lca = [] (int u ,int v) -> int {
			while (top[u] != top[v]) {
				if (dep[top[u]] < dep[top[v]]) std :: swap (u ,v) ;
				u = fa[top[u]] ;
			} return dep[u] < dep[v] ? u : v ;
		} ;
		
		int m ; std :: cin >> m ; while (m --> 0) {
			int s ,t ,ox ,oy ,r ;
			std :: cin >> s >> t >> ox >> oy >> r ;
			if (!ox && !oy) std :: cout << (s == t) << '\n' ;
			else if (!ox || !oy) std :: cout << "1\n" ;
			else {
				int anc = Lca (s ,t) ;
				std :: cout << dep[s] + dep[t] - (dep[anc] << 1) + 1 << '\n' ;
			}
		}
	}
	return 0 ;
}
