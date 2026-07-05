#include <iostream>
#include "perm.h"
#include <vector>
#include <algorithm>

#define ll long long
#define maxn 100007

using namespace std;

ll tt[maxn];

void init(int c, int t) {
    return;
}

bool cmp( int s1 , int s2 )
{
    return tt[s1] > tt[s2];
}

vector<int> perm(int n) {
    vector< int >ans , vis , t , p;
    ans.resize( n ); vis = t = ans; int pos = n - 1;
    for( int i = 0 ; i < n - 1 ; ++i ) {
        ans[i] = query( i + 1 , n - 1 );
        if( ans[i] == 0 ) { pos = i; break; }
    }
    ans[pos] = 0;
    for( int i = n - 1 ; i > pos ; --i )
        ans[i] = query( 0 , i - 1 );
    for( int i = 0 ; i <= pos ; ++i )
        if( !i || ans[i] != ans[i - 1] )
            vis[i] = 1;
        else vis[i] = 0;
    for( int i = n - 1 ;i>= pos ; --i )
        if( i == n - 1 || ans[i] != ans[i + 1] )
            vis[i] = 1;
        else vis[i] = 0;
    for( int i = 0 ; i < n ; ++i ) t[i] = 0;
    for( int i = 0 ;i < n ; ++i ) if( vis[i] ) t[ans[i]] = 1;
    for( int i = 0 ; i < n ; ++i ) if( !vis[i] ) p.push_back( i );
    for( int i = 0 ; i < n ; ++i ) tt[i] = ans[i];
    sort( p.begin() , p.end() , cmp );
    ll tot = 0;
    for( int i = n - 1 ;i >= 0 ; --i )
        if( !t[i] ) {
            ans[p[tot ++]] = i;
        }
    return ans;
}
