#include<bits/stdc++.h>
#include "perm.h"
using namespace std ;

void init( int c, int t ) { return ; }
std::vector<int> perm( int n )
{
	int l = 0, r = n - 1 ;
	
	while( l < r )
	{
		int mid = l + r >> 1 ;
		int que = query( 0, mid ) ;
		if( que == 0 )	l = mid + 1 ;
		else			r = mid ;
	}
	
	std::vector<int> ans(n), vec ;
	
	int up = 0, que ;
	
	for(int i=1; i<n; i++)
	{
		if( up > i )	ans[vec.back()] = i, vec.pop_back() ;
		else if( l == 0 || query( 0, r ) <= i )
		{
			int len = 0, stp = ( 1 << (int)( log( n - 1 - r ) / log( 2 ) ) ) ;
			while( stp )
			{
				if( r + len + stp >= n )
				{
					stp >>= 1 ;
					continue ;
				}
				que = query( l, r + len + stp ) ;
				if( que <= i )	len += stp ;
				stp >>= 1 ;
			}
			up = query( l, r + len + 1 ) ;
			ans[r+len+1] = i ;
			for(int j=r+1; j<=r+len; j++)	vec.push_back( j ) ;
			r += len + 1 ;
		}
		else
		{
			int len = 0, stp = 1 << (int)( log( l + 1 ) / log( 2 ) ) ;
			while( stp )
			{
				if( l - len - stp < 0 )
				{
					stp >>= 1 ;
					continue ;
				}
				que = query( l - len - stp, r ) ;
				if( que <= i )	len += stp ;
				stp >>= 1 ;
			}
			up = query( l - len - 1, r ) ;
			ans[l-len-1] = i ;
			for(int j=l-len; j<l; j++)	vec.push_back( j ) ;
			l -= len + 1 ;
		}
	}
	
    return ans ;
}