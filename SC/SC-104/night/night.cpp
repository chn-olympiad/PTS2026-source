#include <bits/stdc++.h>

using namespace std ;

inline int read()
{
	int x = 0 , f = 1 ; char ch = 0 ;
	while(ch < '0' || ch > '9'){if(ch == '-') f = -1 ; ch = getchar() ;}
	while(ch >= '0' && ch <= '9'){x = (x << 3) + (x << 1) + (ch ^ 48) ; ch = getchar() ;}
	return x * f ;
}

const int N = 5000 ;

int ans , res[N] , n , m , a[N] , b[N] , s[N] , idx ;

inline void dfs(int now , int limit)
{
//	cout << now << endl ;
	if(ans) return ;
	if(now == limit)
	{
		int l = 1000 , r = 999 ;
		for(int i = 1 ; i <= n ; i ++ ) res[++r] = a[i] ;
		for(int i = 1 ; i <= limit ; i ++ )
		{
			if(s[i] == 1) res[++r] = res[l] ^ res[l + 1] , l += 2 ;
			else res[--l] = res[r] ^ res[r - 1] , r -= 2 ;
		}
		bool flag = true ;
		for(int i = 1 ; i <= m ; i ++ , l ++ )
		{
			if(b[i] != res[l]) 
			{
				flag = false ;
				break ;
			}
		}
		if(flag)
		{
			ans = 1 ;
			puts("Yes") ;
			for(int i = 1 ; i <= limit ; i ++ ) printf("%d " , s[i]) ;
			puts("") ;
		}
		return ;
	}
	s[now + 1] = 1 ; dfs(now + 1 , limit) ;
	s[now + 1] = 2 ; dfs(now + 1 , limit) ;
}


inline void solve1()
{
	dfs(0 , n - m) ;
	if(!ans) puts("No") ;
	return ; 
} 

inline void solve2()
{
	int ans = 0 ;
	for(int i = 1 ; i <= n ; i ++ ) ans ^= a[i] ;
	if(ans == b[1])
	{
		puts("Yes") ;
		for(int i = 1 ; i < n ; i ++ ) printf("1 ") ;
		puts("") ;
	}
	else puts("No") ;
	return ;
}

int check(int l , int r)
{
	int k = r + l - 1 ;
//	cout << l << " " << r << endl ;
	while(k)
	{
//		cout << l << " " << r << " " << k << endl ;
		if(l == 1 && r == 1) return 2 ;
		if(l >= 2)
		{
//			for(int i = 1 ; i <= l / 2 ; i ++ ) printf("1 ") ;
			k -= l / 2 ;
			r += l / 2 ;
			l %= 2 ;
		}
		if(r >= 2)
		{
//			for(int i = 1 ; i <= r / 2 ; i ++ ) printf("2 ") ;
			k -= r / 2 ;
			l += r / 2 ;
			r %= 2 ;
		}
	}
	return l ;
}

inline void solve3()
{
	int ans = 0 , sum = 0 , l , r ;
	for(int i = 1 ; i <= n ; i ++ )
	{
		for(int j = i ; j <= n ; j ++ )
		{
			sum = 0 ;
			for(int k = i ; k <= j ; k ++ ) sum ^= a[k] ;
			if(sum == b[1])
			{
				int num1 = check(i - 1 , n - j) , num2 = check(0 , j - i + 1) ;
				if(num1 == 2 || num2 == 2) continue ;
				if(num1 + num2 == 1) continue ;
				ans = 1 , l = i , r = j ;
				break ;
			}
			if(sum == b[1])
			{
				int num1 = check(i - 1 , n - j) , num2 = check(0 , j - i + 1) ;
				if(num1 == 2 || num2 == 2) continue ;
				if((num1 + num2) % 2 == 0) continue ;
				ans = 1 , l = i , r = j ;
				break ;
			}
		}
		if(ans) break ;
	}
	if(!ans)
	{
		puts("No") ;
		return ;
	}
	puts("Yes") ;
	sum = r - l + 1 ;
//	cout << l << " " << r << endl ;
	l -- , r = n - r ;
	int k = r + l - 1 ;
//	cout << l << " " << r << endl ;
	while(k)
	{
//		cout << l << " " << r << " " << k << endl ;
		if(l >= 2)
		{
			for(int i = 1 ; i <= l / 2 ; i ++ ) printf("1 ") ;
			k -= l / 2 ;
			r += l / 2 ;
			l %= 2 ;
		}
		if(r >= 2)
		{
			for(int i = 1 ; i <= r / 2 ; i ++ ) printf("2 ") ;
			k -= r / 2 ;
			l += r / 2 ;
			r %= 2 ;
		}
	}
//	cout << 1 << endl ;
	if(l) r = sum , l = 0 ;
	else l = sum , r = 0 ;
	k = r + l - 1 ;
//	cout << l << " " << r << endl ;
	while(k)
	{
		if(l >= 2)
		{
			for(int i = 1 ; i <= l / 2 ; i ++ ) printf("1 ") ;
			k -= l / 2 ;
			r += l / 2 ;
			l %= 2 ;
			
		}
		if(r >= 2)
		{
			for(int i = 1 ; i <= r / 2 ; i ++ ) printf("2 ") ;
			k -= r / 2 ;
			l += r / 2 ;
			r %= 2 ;
		}
	}
	puts("") ;
}

inline void solve()
{
//	cout << ++idx << endl ;
	ans = 0 ;
	n = read() , m = read() ;
	for(int i = 1 ; i <= n ; i ++ ) a[i] = read() ;
	for(int i = 1 ; i <= m ; i ++ ) b[i] = read() ;
	if(n <= 16 && m <= 16)
	{
		solve1() ;
		return ;
	 }
	if(m == 1)
	{
		solve2() ;
		return ;
	}
	if(m == 2)
	{
		solve3() ;
		return ;
	}
}

signed main()
{
	freopen("night.in" , "r" , stdin) ;
	freopen("night.out" , "w" , stdout) ;
	int c = read() , T = read() ;
	while(T -- ) solve() ;
	return 0 ;
 } 