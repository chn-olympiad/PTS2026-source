#include <bits/stdc++.h>

using namespace std ;

inline int read()
{
	int x = 0 , f = 1 ; char ch = 0 ;
	while(ch < '0' || ch > '9'){if(ch == '-') f = -1 ; ch = getchar() ;}
	while(ch >= '0' && ch <= '9'){x = (x << 3) + (x << 1) + (ch ^ 48) ; ch = getchar() ;}
	return x * f ;
}

const int N = 210 , M = 1e6 + 10 ;

char ss[N] ;
int a[N] , s[N] , res[M] , n , k , ans , res1[M] ;

inline void dfs(int now , int limit)
{
	if(ans) return ;
	if(now == limit)
	{
		bool flag = false ;
		for(int i = 1 ; i <= limit - n + 1 ; i ++ )
		{
			bool bb = true ;
			for(int j = 1 ; j <= n ; j ++ ) if(s[j] != a[i + j - 1]) 
			{
				bb = false ;
				break ;
			}
			if(bb)
			{
				flag = true ;
				break ;
			}
		}
		if(!flag) return ;
		int sum = 0 ;
		for(int i = 1 ; i <= limit ; i ++ )
		{
			for(int j = i ; j <= limit ; j ++ )
			{
				int flag = 1 ;
				for(int k = i ; k <= j ; k ++ )
				{
					if(a[k] > s[k - i + 1])
					{
						flag = 0 ;
						break ;
					}
					else if(a[k] < s[k - i + 1])
					{
						flag = 2 ;
						break ;
					}
				}
				if(flag == 1 && j - i + 1 < n || flag == 2) sum ++ ;
			}
	 	}
	 	if(sum != k) return ;
	 	ans = limit ;
	 	for(int i = 1 ; i <= limit ; i ++ ) res[i] = a[i] ;
	 	return ;
	}
	a[now + 1] = 0 , dfs(now + 1 , limit) ;
	a[now + 1] = 1 , dfs(now + 1 , limit) ;
}

inline void solve1()
{
	for(int i = n ; i <= 15 ; i ++ )
	{
		dfs(0 , i) ;
		if(ans) 
		{
			for(int i = 1 ; i <= ans ; i ++ ) printf("%d" , res[i]) ;
			puts("") ;
			return ;
		}
	} 
	puts("Impossible") ;
}

inline void solve2()
{
	if(n * (n + 1) / 2 - 1 > k) 
	{
		puts("Impossible") ;
		return ;
	}
	if(n * (n + 1) / 2 - 1 == k)
	{
		for(int i = 1 ; i <= n ; i ++ ) printf("0") ;
		puts("") ;
		return ;
	}
	int kk = k ;
	k -= (n + 1) * n / 2 - 1 ;
	int idx = 0 ;
//	cout << n << endl ;
	while(k >= n - 1)
	{
		res[++idx] = 0 ;
		k -= n - 1 ;
//		cout << k << endl ;
	 } 
//	cout << 2 << endl ;
	while(k)
	{
		res[++idx] = 1 ;
		int sum = 1 ;
		while(k >= sum)
		{
			k -= sum ;
			res[++idx] = 0 ;
			sum ++ ;
		}
	}
	k = kk ;
	int idx1 = 0 ;
	if(k >= n - 1)
	{
		k -= (n + 1) * n / 2 - 1 ;
		while(k >= n - 1)
		{
			res1[++idx1] = 0 ;
			k -= n - 1 ;
	//		cout << k << endl ;
		 } 
	//	cout << 2 << endl ;
		idx1 -- , k += n - 1 ;
		while(k)
		{
			res1[++idx1] = 1 ;
			int sum = 1 ;
			while(k >= sum)
			{
				k -= sum ;
				res1[++idx1] = 0 ;
				sum ++ ;
			}
		}
	}
	cout << idx1 << " " << idx << endl ;
	if(idx1 < idx)
	{
		for(int i = 1 ; i <= n ; i ++ ) printf("0") ;
		for(int i = 1 ; i <= idx1 ; i ++ ) printf("%d" , res1[i]) ;
		puts("") ;
		return ;
	}
	for(int i = 1 ; i <= n ; i ++ ) printf("0") ;
	for(int i = 1 ; i <= idx ; i ++ ) printf("%d" , res[i]) ;
	puts("") ;
	return ;
}

inline void solve()
{
	ans = 0 ;
	n = read() , k = read() ;
	memset(s , 0 , sizeof s) ;
	for(int i = 1 ; i <= n ; i ++ ) cin >> ss[i] , s[i] = ss[i] - '0' ;
	bool flag = true ;
	for(int i = 1 ; i <= n ; i ++ ) if(s[i] != 0)
	{
		flag = false ;
		break ;
	}
	if(flag)
	{
		solve2() ;
		return ;
	} 
	if(n <= 15)
	{
		solve1() ;
		return ;
	}
	puts("Impossible") ;
}

signed main()
{
	freopen("string.in" , "r" , stdin) ;
	freopen("string.out" , "w" , stdout) ;
	int c = read() , T = read() ;
	while(T -- ) solve() ;
	return 0 ;
}