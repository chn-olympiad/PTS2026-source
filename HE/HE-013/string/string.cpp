#include "bits/stdc++.h"
#define f(i ,m ,n ,x) for (int i = (m) ,i##END = (n) ; i <= i##END ; i += (x))

int main (void) {
	freopen ("string.in" ,"r" ,stdin) ;
	freopen ("string.out" ,"w" ,stdout) ;
	std :: ios :: sync_with_stdio (false) ,
	std :: cin.tie (nullptr) ,std :: cout.tie (nullptr) ;
	
	auto Check = [] (const std :: string &a ,const std :: string &b) -> bool {
		int lena = a.length () ,lenb = b.length () ;
		f (i ,0 ,std :: min (lena ,lenb) - 1 ,1) {
			if (a[i] == '0' && b[i] == '1') return true ;
			if (a[i] == '1' && b[i] == '0') return false ;
		} return lena < lenb ;
	} ;
	
	int c ,T ; std :: cin >> c >> T ; while (T --> 0) {
		int n ,K ; std :: string str ; std :: cin >> n >> K >> str ;
		
		int ls = str.length () ;
		bool can (false) ;
		f (len ,ls ,15 ,1) {
			f (i ,0 ,(1 << len) - 1 ,1) {
				bool flag (false) ;
				f (k ,0 ,len - 1 - ls + 1 ,1) {
					static std :: string t ; t = "" ;
					f (j ,k ,k + ls - 1 ,1) {
						if (i >> j & 1) t += '1' ;
						else t += '0' ;
					} if (t == str) { flag = true ; break ;}
				}
				
				if (!flag) continue ;
				
				int cnt = 0 ;
				f (l ,0 ,len - 1 ,1) {
					f (r ,l ,len - 1 ,1) {
						static std :: string t ; t = "" ;
						f (j ,l ,r ,1) {
							if (i >> j & 1) t += '1' ;
							else t += '0' ;
						} if (Check (t ,str)) cnt++ ;
						if (cnt > K) break ;
					} if (cnt > K) break ;
				} 
				
				if (cnt == K) {
					can = true ;
					f (k ,0 ,len - 1 ,1) 
						std :: cout << (i >> k & 1) ; std :: cout << '\n' ;
					break ;
				}
			} if (can) break ;
		} if (!can) std :: cout << "Impossible\n" ;
	}
	return 0 ;
}
