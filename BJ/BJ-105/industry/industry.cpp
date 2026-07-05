#include <iostream>
#include <vector>
#include <algorithm>

#define ll long long
#define maxn 200007

using namespace std;

ll T, n , m , f[maxn] , g[maxn] , fa[maxn] , pos[maxn] , a[maxn] , b[maxn] , tot1 , tot2 , w[maxn] , val[maxn] , vis[maxn] , hs[maxn];
vector< ll >v[maxn]; ll dfn[maxn] , cnt , d2[maxn] , sz[maxn];

void dfs( int k )
{
    f[k] = 0; dfn[k] = ++cnt; d2[cnt] = k; sz[k] = 1;
    for( int i = 0 ; i < v[k].size() ; ++i )
        if( v[k][i] != fa[k] ) {
            fa[v[k][i]] = k; dfs( v[k][i] ); f[k] = max( f[k] , f[v[k][i]] + 1 );
            sz[k] += sz[v[k][i]];
            hs[k] += hs[v[k][i]] * 114154;
        }
    hs[k] ^= sz[k]; hs[k] += 1;
}

void dfs2( int k )
{
    ll sum = g[k];
    for( int i = 0 ; i < v[k].size() ; ++i )
        if( v[k][i] != fa[k] ) {
            g[v[k][i]] = max( g[v[k][i]] , sum + 1 );
            sum = max( sum , f[v[k][i]] + 1 );
        }
    sum = 0;
    for( int i = (ll)v[k].size() - 1 ; i >= 0 ; --i )
        if( v[k][i] != fa[k] ) {
            g[v[k][i]] = max( g[v[k][i]] , sum + 1 );
            sum = max( sum , f[v[k][i]] + 1 );
        }
    for( int i = 0 ; i < v[k].size() ; ++i )
        if( v[k][i] != fa[k] )
            dfs2( v[k][i] );
}

bool cmp( ll s1 , ll s2 )
{
    return f[s1] < f[s2];
}

bool cmp3( ll s1 ,ll s2 )
{
    return w[s1] > w[s2];
}

bool cmp2( ll s1 ,ll s2 )
{
    tot1 = tot2 = 0;
    if( s1 <= n ) {
        for( int i = dfn[s1] + 1 ; i < dfn[s1] + sz[s1] ; ++i )
            a[++tot1] = d2[i];
    }else {
        s1 -= n;
        for( int i = 1 ; i <= n ; ++i ) vis[i] = 0;
        ll now = s1;
        while( now ) {
            vis[now] = 1; now = fa[now];
        }
        for( int i = 1 ; i < dfn[s1] ; ++i ) if( !vis[d2[i]] ) a[++tot1] = d2[i];
        for( int i = dfn[s1] + sz[s1] ; i <= n ; ++i ) a[++tot1] = d2[i];
        for( int i = 1 ; i <= n ; ++i ) if( vis[i] && i > 1 ) a[++tot1] = i + n;
    }
    swap( s1 , s2 );
   if( s1 <= n ) {
        for( int i = dfn[s1] + 1 ; i < dfn[s1] + sz[s1] ; ++i )
            b[++tot1] = d2[i];
    }else {
        s1 -= n;
        for( int i = 1 ; i <= n ; ++i ) vis[i] = 0;
        ll now = fa[s1];
        while( now ) {
            vis[now] = 1; now = fa[now];
        }
        for( int i = 1 ; i < dfn[s1] ; ++i ) if( !vis[d2[i]] ) b[++tot1] = d2[i];
        for( int i = dfn[s1] + sz[s1] ; i <= n ; ++i ) b[++tot1] = d2[i];
        for( int i = 1 ; i <= n ; ++i ) if( vis[i] && i > 1 ) b[++tot1] = i + n;
    }
    sort( a + 1 , a + tot1 + 1 , cmp3 );
    sort( b + 1 , b + tot2 + 1 , cmp3 );
   // for( int i = 1 ; i <= tot1 ; ++i ) cout << a[i] <<" ";
  //  cout << "kkk\n";
   // for( int i = 1 ; i <= tot2 ; ++i ) cout << b[i] <<" ";
   // cout << "kkk2\n";
    for( int i = 1 ; i<= min( tot1 , tot2 ) ; ++i )
        if( w[a[i]] > w[b[i]] )
            return 0;
        else if( w[a[i]] < w[b[i]] ) return 1;
    return tot1 <tot2;
}

int main()
{
    freopen( "industry.in" , "r" , stdin );
    freopen( "industry.out" , "w" , stdout );
    cin >>T;
        cin >> n;
        for( int i = 1 ; i < n ; ++i ) {
            ll s1 ,s2; cin >> s1 >>s2;
            v[s1].push_back( s2 ); v[s2].push_back( s1 );
        }
        dfs( 1 ); dfs2( 1 );

        for( int i = 1 ; i <= n ; ++i ) f[i + n] = g[i] - 1 ;
        for( int i = 1 ; i <= 2 * n ; ++i ) pos[i] = i;
        sort( pos + 1 , pos + 2 * n + 1 , cmp );
        ll lst = 0 , tot = 0;
        for( int i = 1 ; i <= 2 * n ; ++i ) {

            if( f[pos[i]] != f[pos[i + 1]] ) {
                sort( pos + lst + 1 , pos + i + 1 , cmp2 );
                for( int j = lst + 1 ; j <= i ; ++j )
                    if( j != lst + 1 && !cmp2( pos[j] , pos[j - 1] ) ) {
                        w[pos[j]] = w[pos[j - 1]];
                    }else w[pos[j]] = ++tot;
                lst = i;
            }
        }
       // cout <<"\n\n\n";
        //cout << cmp2( 5 , 15 ) <<" " << cmp2( 15 , 5 ) << "\n";
        //for( int i = 1; i < n ; ++i )
       //     for( int j = i + 1 ;j <= n ; ++j )
        // if( w[i] == w[j] && hs[i] != hs[j] )
        //            cout << i <<" " <<j <<" " << max( f[i] , f[j] ) <<"\n";
       // return 0;
        cin >>m;
        while( m -- ) {
            ll x , y , o1 , o2 , q;
            cin >> x >> y >>o1 >>o2 >> q;
            if( o1 == 0 && o2 == 0 ) {
                ll s = 1;
                for( int i = 1 ; i <= n ; ++i ) val[i] = w[i];
                ll tmp = x;
                while( x ) {
                    val[fa[x]] = w[x + n];
                    x = fa[x];
                }
                val[tmp] = 2 * n;
               // f
                for( int i = 1; i <= n ; ++i )
                    if( val[i] > val[y] ) s ++;
                cout << ( s <= q ) << "\n";
            }
        }
    return 0;
}
