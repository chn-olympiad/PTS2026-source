#include "bits/stdc++.h"
#define f(i ,m ,n ,x) for (int i = (m) ,i##END = (n) ; i <= i##END ; i += (x))
#include "perm.h"

int C ;

void init (int c ,int t) { return C = c ,void () ;}

std :: vector < int > perm (int n) {
	if (C == 9 || C == 10) {
		std :: queue < int > q ;
		std :: vector < std :: pair < int ,int > > ans ;
		int nowr = 0 ;
		ans.emplace_back (std :: make_pair (0 ,0)) ;
		int las = 1 ,j = 1 ; f (ReTF ,1 ,n - 1 ,1) {
			if (las == n) break ;
			int x ;
			while (j <= n - 1 && (x = query (0 ,j)) == las) j++ ;
			int pos = j ;
			ans.emplace_back (std :: make_pair (pos ,las)) ;
			f (i ,nowr + 1 ,pos - 1 ,1) q.emplace (i) ;
			f (i ,1 ,x - las - 1 ,1) {
				int cur = q.front () ; q.pop () ;
				ans.emplace_back (std :: make_pair (cur ,x - i)) ;
			} nowr = pos ,las = x ,j++ ;
		} 
		
		std :: sort (ans.begin () ,ans.end ()) ;
		//std :: cerr << cnt << '\n' ;
		std :: vector < int > outp ;
		for (auto pr : ans) outp.emplace_back (pr.second) ;
		//for (auto x : outp) std :: cerr << x << ' ' ; std :: cerr << '\n' ;
		//std :: cerr << "ok" << '\n' ;
		return outp ;
	}
	
	if (C == 11 || C == 12) {
		int nowl ,nowr ;
		std :: queue < int > q ;
		std :: vector < int > a ;
		std :: vector < std :: pair < int ,int > > ans ;
		f (i ,0 ,n - 1 ,1) a.emplace_back (i) ;
		std :: mt19937 rnd (std :: chrono :: system_clock ::
		now ().time_since_epoch ().count ()) ;
		std :: shuffle (a.begin () ,a.end () ,rnd) ;
		for (auto x : a) if (query (x ,x)) { nowl = nowr = x ; break ;}
		//std :: cerr << nowl << ' ' << nowr << '\n' ;
		
		ans.emplace_back (std :: make_pair (nowl ,0)) ;
		int las = 1 ; f (ReTF ,1 ,n - 1 ,1) {
			if (las == n) break ;
			if (nowl == 0) { nowr++ ,las++ ,ans.emplace_back (std :: make_pair (nowr ,las - 1)) ; continue ;}
			if (nowr == n - 1) { nowl-- ,las++ ,ans.emplace_back (std :: make_pair (nowl ,las - 1)) ; continue ;}
			if (query (nowl - 1 ,nowr) == las) nowr++ ,las++ ,ans.emplace_back (std :: make_pair (nowr ,las - 1)) ;
			else nowl-- ,las++ ,ans.emplace_back (std :: make_pair (nowl ,las - 1)) ;
		}
		
		std :: sort (ans.begin () ,ans.end ()) ;
		//std :: cerr << cnt << '\n' ;
		std :: vector < int > outp ;
		for (auto pr : ans) outp.emplace_back (pr.second) ;
		//for (auto x : outp) std :: cerr << x << ' ' ; std :: cerr << '\n' ;
		//std :: cerr << "ok" << '\n' ;
		return outp ;
	}
	
	int nowl ,nowr ;
	std :: queue < int > q ;
	std :: vector < int > a ;
	std :: vector < std :: pair < int ,int > > ans ;
	f (i ,0 ,n - 1 ,1) a.emplace_back (i) ;
	std :: mt19937 rnd (std :: chrono :: system_clock ::
	now ().time_since_epoch ().count ()) ;
	std :: shuffle (a.begin () ,a.end () ,rnd) ;
	for (auto x : a) if (query (x ,x)) { nowl = nowr = x ; break ;}
	
	ans.emplace_back (std :: make_pair (nowl ,0)) ;
	int las = 1 ; f (ReTF ,1 ,n - 1 ,1) {
		//if (ReTF == 10 || ReTF == 100 || ReTF == 1000 || ReTF == 10000 || ReTF == 20000 || ReTF == 29999) std :: cerr << "ok\n" ;
		if (las == n) break ;
//		std :: cerr << "now : " << nowl << ' ' << nowr << ' ' << las << '\n' ;
		int l = 0 ,r = nowl - 1 ,pos = -1 ,x = -1 ;
		while (l <= r) {
			int mid = l + r >> 1 ;
			int zzz = query (mid ,nowr) ;
			if (zzz != las) l = (pos = mid) + 1 ,x = zzz ;
			else r = mid - 1 ; 
		} if (~pos) {
			ans.emplace_back (std :: make_pair (pos ,las)) ;
			f (i ,pos + 1 ,nowl - 1 ,1) q.emplace (i) ;//,std :: cerr << "in que : " << i << '\n' ;
			f (i ,1 ,x - las - 1 ,1) {
				int cur = q.front () ; q.pop () ;
//				std :: cerr << "out que : " << cur << '\n' ;
				ans.emplace_back (std :: make_pair (cur ,x - i)) ;
			} nowl = pos ,las = x ;
//			std :: cerr << "lzk " << nowl << ' ' << nowr << ' ' << las << '\n' ;
//			for (auto pr : ans)
//				std :: cerr << pr.first << ' ' << pr.second << '\n' ;
			continue ;
		} 
		
		l = nowr + 1 ,r = n - 1 ,pos = -1 ;
		while (l <= r) {
			int mid = l + r >> 1 ;
			int zzz = query (nowl ,mid) ;
			if (zzz != las) r = (pos = mid) - 1 ,x = zzz ;
			else l = mid + 1 ; 
		} ans.emplace_back (std :: make_pair (pos ,las)) ;
		f (i ,nowr + 1 ,pos - 1 ,1) q.emplace (i) ;
		f (i ,1 ,x - las - 1 ,1) {
			int cur = q.front () ; q.pop () ;
			ans.emplace_back (std :: make_pair (cur ,x - i)) ;
		} nowr = pos ,las = x ;
		
//		std :: cerr << "lzk " << nowl << ' ' << nowr << ' ' << las << '\n' ;
//		for (auto pr : ans)
//			std :: cerr << pr.first << ' ' << pr.second << '\n' ;
	}
	
	std :: sort (ans.begin () ,ans.end ()) ;
	//std :: cerr << cnt << '\n' ;
	std :: vector < int > outp ;
	for (auto pr : ans) outp.emplace_back (pr.second) ;
	//for (auto x : outp) std :: cerr << x << ' ' ; std :: cerr << '\n' ;
	//std :: cerr << "ok" << '\n' ;
	return outp ;
} 

//grader.cpp -o perm -std=gnu++14 -O2 -static -Wshadow -Wall -Wextra

//#include "perm.h"
//
//void init(int c, int t) {
//    return;
//}
//std::vector<int> perm(int n) {
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
//}
