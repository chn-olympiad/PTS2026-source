#include<iostream>
#include<deque>
using namespace std;

#define N 255

int arr[2*N], brr[2*N], n, m;

namespace sub1
{
	bool ret = 0;
	int opt[N];
	void dfs( int x, deque<int> q )
	{
//		cout << x << "qwq\n";
//		for ( auto u : q ) cout << u << " ";
//		cout << "\n";
		if ( x == n - m + 1 )
		{
			int i = 1;
			bool flag = 1;
			while( !q.empty() )
			{
				if ( q.front() != brr[i] )
				{
					flag = 0;
					break;
				}
				q.pop_front();
				i ++;
			}
			ret |= flag;
			return;
		}
		if ( ret ) return;
		int xx = q.front();
		q.pop_front();
		int yy = q.front();
		q.pop_front();
		q.push_back( xx ^ yy );
		opt[x] = 1;
		dfs( x+1, q );
		q.push_front( yy ), q.push_front( xx ), q.pop_back();//还原
		if ( ret ) return;
		xx = q.back();
		q.pop_back();
		yy = q.back();
		q.pop_back();
		q.push_front( xx ^ yy );
		opt[x] = 2;
		dfs( x+1, q );
	}
};
void solve( int c, int t )
{
	int sum1 = 0, sum2 = 0;
	cin >> n >> m;
	for ( int i = 1; i <= n; i ++ ) cin >> arr[i], sum1 ^= arr[i];
	for ( int i = 1; i <= m; i ++ ) cin >> brr[i], sum2 ^= brr[i];
	if ( sum1 != sum2 )
	{
		cout << "No\n";
		return;
	}
	if ( c <= 2 )
	{
		sub1::ret = 0;
		deque <int> q;
		for ( int i = 1; i <= n; i ++ ) q.push_back( arr[i] );
		sub1::dfs( 1, q );
		if ( sub1::ret == 1 )
		{
			cout << "Yes\n";
			for ( int i = 1; i <= n - m; i ++ ) cout << sub1::opt[i] << " ";
			cout << "\n";
		}
		else cout << "No\n";
	}
	else if ( c == 3 ) 
	{
		cout << "Yes\n";
		for ( int i = 1; i <= n - m; i ++ ) cout << 1 << " ";
		cout << "\n";
		return;
	}
	else if ( c <= 6 )
	{
		for ( int i = 1; i <= n; i ++ ) arr[i+n] = arr[i];
		for ( int i = 1; i <= n; i ++ )
		{
			int r = i + n - 1;
			if ( arr[i] == brr[1] || arr[r] == brr[2] )
			{
				cout << "Yes\n";
				for ( int j = 1; j <= n - m; j ++ ) cout << "1 ";
				cout << endl;
				return;
			}
		}
		cout << "No\n";
		return;
	}
}
int main()
{
	freopen( "night.in", "r", stdin );
	freopen( "night.out", "w", stdout );
	int c, t;
	cin >> c >> t;
	while( t -- ) solve( c, t );
	return 0;
}