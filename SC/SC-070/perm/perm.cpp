#include "perm.h"
#include<iostream>
#include<vector>
using namespace std;

#define N 30005

vector < pair<int, int> > und;
vector <int> que;
int res[N], rec[2][N], n;
void init( int c, int t )
{
	return;
}
int query_mem( int l, int r )
{
	l ++, r ++;
	if ( l == 1 )
	{
		if ( rec[0][r] == -1 ) return rec[0][r] = query( l-1, r-1 );
		return rec[0][r];
	}
	else if ( r == n )
	{
		if ( rec[1][l] == -1 ) return rec[1][l] = query( l-1, r-1 );
		return rec[1][l];
	}
	return query( l-1, r-1 );
}
vector<int> perm( int nn )
{
	n = nn;
	for ( int i = 1; i <= n; i ++ ) res[i] = -1, rec[0][i] = rec[1][i] = -1;
	und.clear(), que.clear();
	//find 0
	int l = 1, r = n;
	while( l < r )/*最小的不是0的位置*/
	{
		int mid = ( l + r ) >> 1;
		if ( query_mem( 1-1, mid-1 ) != 0 ) r = mid;
		else l = mid + 1;
	}
	res[l] = 0;
//	cout << "getans" << l << endl;
	int L = l, R = l, las = 0;
	for ( int i = 1; i < n; i ++ )
	{
//		cout << i << "::" << L << " " << R << endl;
		if ( i < las || ( L != R && ( las = query_mem( L-1, R-1 ) ) > i ) )
		{
			und.push_back( make_pair( i, L ) );
			continue;
		}
		if ( query_mem( 1-1, R-1 ) == i )//在线段右边
		{
			int l = R + 1, r = n;
			while( l < r )/*寻找最小的不是i的位置*/
			{
				int mid = ( l + r ) >> 1;
				if ( query_mem( L-1, mid-1 ) != i ) r = mid;
				else l = mid + 1;
			}
			res[l] = i, R = l;
		}
		else 
		{
			int l = 1, r = L - 1;
			while( l < r )/*寻找最大的不是i的位置*/
			{
				int mid = ( l + r + 1 ) >> 1;
				if ( query_mem( mid-1, R-1 ) != i ) l = mid;
				else r = mid - 1;
			}
			res[r] = i, L = r;
		}
	}
//	cout << "out\n";
	for ( int i = 1; i <= n; i ++ )
	{
		if ( res[i] == -1 ) que.push_back( i );
	}
	for ( auto x : und )
	{
		auto pos = lower_bound( que.begin(), que.end(), x.second );
		res[*pos] = x.first, que.erase( pos );
	}
	vector<int> ret;
	for ( int i = 1; i <= n; i ++ ) ret.push_back( res[i] );// cout << res[i] << " ";
//	cout << "\n";
	return ret;
}

