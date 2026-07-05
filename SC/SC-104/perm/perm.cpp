#include "perm.h"

const int N = 110 ;

int a[N][N] , flag , st[N] , vis[30010] , s[30010] , cc , num[30010] , ls[30010] , rs[30010] , ss[30010] ;

std::vector<int> ans ;

void init(int c, int t) 
{
	cc = c ;
    return;
}

inline void dfs(int now , int limit)
{
	if(flag) return ;
	if(now == limit - 1)
	{
		for(int i = 0 ; i < limit ; i ++ )
		{
			for(int j = 0 ; j < limit ; j ++ ) vis[j] = 0 ;
			int idx = 0 ;
			for(int j = i ; j < limit ; j ++ )
			{
				vis[s[j]] = 1 ;
				while(vis[idx]) idx ++ ;
				if(a[i][j] != idx) return ;
			}
		}
		flag = true ;
		for(int i = 0 ; i < limit ; i ++ ) ans.push_back(s[i]) ;
	}
	else
	{
		for(int i = 0 ; i < limit ; i ++ )
		{
			if(!st[i]) st[i] = true , s[now + 1] = i , dfs(now + 1 , limit) , st[i] = false ;
		}
	}
}

inline void solve1(int n)
{
	for(int i = 0 ; i < n ; i ++ )
	{
		for(int j = i ; j < n ; j ++ ) a[i][j] = query(i , j) ;
	}
	flag = false ;
	for(int i = 0 ; i < n ; i ++ ) st[i] = false ;
	dfs(-1 , n) ;
}

inline void solve2(int n)
{
	int l = 0 , r = n - 1 , mid ;
//	std::cout << 1 << std::endl ;
	while(l < r)
	{
		mid = (l + r) >> 1 ;
		if(query(l , mid) > 0) r = mid ;
		else l = mid + 1 ;
	}
//	std::cout << query(7 , 8) << std::endl ;
	for(int i = 0 ; i < n ; i ++ ) s[i] = 0 ;
	for(int i = 1 ; i < n ; i ++ )
	{
		if(r < n - 1)
		{
			if(query(l , r + 1) == i + 1) s[++r] = i ;
			else s[--l] = i;
		}
		else
		{
			s[--l] = i ;
		}
	}
//	std::cout << 1 << std::endl ;
	for(int i = 0 ; i < n ; i ++ ) ans.push_back(s[i]) ;
//	for(int i = 0 ; i < n ; i ++ ) std::cout << s[i] << " " ;
}

inline void solve3(int n)
{
	for(int i = 0 ; i < n ; i ++ ) s[i] = 0 ;
	for(int i = 1 ; i < n ; i ++ ) num[i] = query(0 , i) ;
	for(int i = 0 ; i < n ; i ++ ) vis[i] = false ;	
	vis[0] = true ;
	int idx = 1 , pc = 1;
	for(int i = 1 ; i < n ; i ++ )
	{
		if(num[i] > idx)
		{
			s[i] = idx ;
			vis[idx] = true ;
			idx ++ ;
//			std::cout << idx << " " << num[i] << std::endl ;
			for(; idx < num[i] ; idx ++ )
			{
				while(s[pc]) pc ++ ;
//				std::cout << idx << "   " << pc << std::endl ;
				s[pc] = idx ;
				vis[idx] = true ;
			}
		}
	}
//	std::cout << s[1] << std::endl ;
	idx = 1 ;
	for(int i = 1 ; i < n ; i ++ )
	{
		if(s[i]) continue ;
		while(vis[idx]) idx ++ ;
		s[i] = idx , vis[idx] = true ;
	}
	for(int i = 0 ; i < n ; i ++ ) ans.push_back(s[i]) ;
//	for(int i = 0 ; i < n ; i ++ ) std::cout << s[i] << " " ;
//	std::cout << std::endl << "0 " ;
//	for(int i = 1 ; i < n ; i ++ ) std::cout << num[i] << " " ;
}

inline void merge(int u , int n)
{
	ls[u] = rs[u] = u ;
	if(ss[u + 1]) rs[u] = rs[u + 1] ;
	if(ss[u - 1]) ls[u] = ls[u - 1] ;
	if(!u || u == n - 1) return ; 
	if(ss[u + 1] && ss[u - 1])
	{
		ls[rs[u + 1]] = ls[u] ;
		rs[ls[u - 1]] = rs[u] ;
		return ;
	}
	if(ss[u + 1])
	{
		ls[rs[u + 1]] = ls[u] ;
		return ;
	}
	if(ss[u - 1])
	{
		rs[ls[u - 1]] = rs[u] ;
		return ;
	}
}

inline void solve4(int n)
{
	for(int i = 0 ; i <= n - 1 ; i ++ ) ls[i] = rs[i] = vis[i] = s[i] = ss[i] = 0 ;
	int l = 0 , r = n - 1 , mid ;
	while(l < r)
	{
		mid = (l + r) >> 1 ;
		if(query(l , mid) > 0) r = mid ;
		else l = mid + 1 ;
	}
//	std::cout << query(l , r) << std::endl ;
	s[l] = 0 , vis[0] = true , ss[l] = true , ls[l] = rs[l] = l ;
	int L = l , R = r ;
	for(int i = 1 ; i < n ; i ++ )
	{	
		
		if(vis[i]) continue ;
//		std::cout << i << std::endl ;
		if(query(L , n - 1) > i) r = n - 1 , l = R + 1 ;
		else r = L - 1  , l = 0 ;
//		if(i == 50) std::cout << l << " " << r << std::endl ;  
		if(!l)
		{
			int res = 0 ;
			while(l <= r)
			{
//				std::cout << l << " " << r << std::endl ;
				mid = (l + r) >> 1 ;
				if(query(mid , R) > i) res = mid , l = mid + 1;
				else r = mid - 1 ; 
				
			}
			l = r = res ;
		}
		else 
		{
			int res = 0 ;
			while(l <= r)
			{
				mid = (l + r) >> 1 ;
				if(query(L , mid) > i) res = mid , r = mid - 1 ;
				else l = mid + 1 ; 
			}
			l = r = res ;
		}
//		if(i == 50) std::cout << l << " " << r << std::endl ;
		s[l] = i , ss[l] = true ;
		merge(l , n) ;
		int idx = i + 1 ;
		vis[i] = true ;
		int nm = query(std::min(l , L) , std::max(r , R)) ;
		if(l < L)
		{
			int pc = rs[l] + 1 ;
			while(idx < nm)
			{
				while(rs[pc]) pc = rs[pc] + 1 ;
//				std::cout << idx << " " << pc << std::endl ;
				s[pc] = idx , vis[idx] = true , ss[pc] = true , merge(pc , n) ;
				idx ++ ;
			}
		}
		else 
		{
			int pc = ls[l] - 1 ;
			while(idx < nm)
			{
				while(ls[pc]) pc = ls[pc] - 1 ;
//				std::cout << idx << " " << pc << std::endl ;
				s[pc] = idx , vis[idx] = true , ss[pc] = true , merge(pc , n) ;
				idx ++ ;
			}
		}
		L = std::min(L , l) , R = std::max(R , r) ;
	}
	for(int i = 0 ; i < n ; i ++ ) ans.push_back(s[i]) ;
//	for(int i = 0 ; i < n ; i ++ ) std::cout << s[i] << " " ;
}

std::vector<int> perm(int n) 
{
	while(!ans.empty()) ans.pop_back() ;
//	if(n <= 10)
//	{
//		solve1(n) ;
//		return ans ;
//	} 
//	std::cout << cc << std::endl ;
	if(cc == 11 || cc == 12)
	{
		
		solve2(n) ;
		return ans ;
	}
	if(cc == 9 || cc == 10) 
	{
		solve3(n) ;
		return ans ;
	}
	solve4(n) ;
	return ans ;
}