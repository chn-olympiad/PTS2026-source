#include "bits/stdc++.h"
#define f(i ,m ,n ,x) for (int i = (m) ,i##END = (n) ; i <= i##END ; i += (x))

const int N = 1000 ;
int a[N] ,b[N] ,p[N] ;

int main (void) {
	freopen ("night.in" ,"r" ,stdin) ;
	freopen ("night.out" ,"w" ,stdout) ;
	std :: ios :: sync_with_stdio (false) ,
	std :: cin.tie (nullptr) ,std :: cout.tie (nullptr) ;
	
	int c ; std :: cin >> c ;
	if (c <= 2) {
		int T ; std :: cin >> T ; while (T --> 0) {
			int n ,m ; std :: cin >> n >> m ;
			f (i ,1 ,n ,1) std :: cin >> a[i] ;
			f (i ,1 ,m ,1) std :: cin >> b[i] ;
			if (n == m) {
				bool flag (false) ;
				f (i ,1 ,n ,1) if (a[i] != b[i]) { flag = true ; break ;}
				if (!flag) std :: cout << "Yes\n\n" ;
				else std :: cout << "No\n" ;
			} else {
				int cnt = n - m ; bool can (false) ;
				f (s ,0 ,(1 << cnt) - 1 ,1) {
					static std :: deque < int > q ; while (!q.empty ()) q.pop_front () ;
					f (i ,1 ,n ,1) q.emplace_back (a[i]) ;
					f (i ,1 ,cnt ,1) {
						int ch = (s >> i - 1) & 1 ;
						if (!ch) {
							p[i] = 1 ;
							int x = q.front () ; q.pop_front () ;
							int y = q.front () ; q.pop_front () ;
							q.emplace_back (x ^ y) ;
						} else {
							p[i] = 2 ;
							int x = q.back () ; q.pop_back () ;
							int y = q.back () ; q.pop_back () ;
							q.emplace_front (x ^ y) ;
						}
					}
					
					bool flag (false) ; int id = 1 ;
					while (!q.empty ()) {
						int x = q.front () ; q.pop_front () ;
						if (x != b[id]) { flag = true ; break ;} id++ ;
					} if (!flag) {
						can = true ;
						std :: cout << "Yes\n" ;
						f (i ,1 ,cnt ,1) std :: cout << p[i] << " \n"[i == cnt] ;
						break ;
					}
				} if (!can) std :: cout << "No\n" ;
			}
		}
	} else {
		int T ; std :: cin >> T ; while (T --> 0) {
			int n ,m ; std :: cin >> n >> m ;
			int xr = 0 ; f (i ,1 ,n ,1) std :: cin >> a[i] ,xr ^= a[i] ;
			f (i ,1 ,m ,1) std :: cin >> b[i] ;
			if (xr == b[1]) {
				std :: cout << "Yes\n" ;
				f (i ,1 ,n - m ,1) std :: cout << 1 << " \n"[i == n - m] ;
			} else std :: cout << "No\n" ;
		}
	}
	return 0 ;
}
