#include <bits/stdc++.h>
#define int long long

using namespace std;

const int N = 1e5 + 5;

int id, n, m, rt;
int tong[N];
vector < int > g[N], siz[N], f[N];
map < vector < int >, int > mp;

void dfs ( int x, int fa ) {
    for ( int v : g[x] ) {
        if ( v != fa ) {
            dfs ( v, x );
            for ( int p : siz[v] ) {
                siz[x].push_back ( p );
            }
        }
    }
    f[x] = siz[x];
    siz[x].push_back ( x );
}

int cmp ( vector < int > x, vector < int > y ) {
    for ( int i = 1; i <= x.size (); i ++ ) {
        for ( int j = 1; j < x.size (); j ++ ) {
            if ( cmp ( f[x[j - 1]], f[x[j]] ) == 0 ) {
                swap ( x[j - 1], x[j] );
            }
        }
    }
    for ( int i = 1; i <= y.size (); i ++ ) {
        for ( int j = 1; j < y.size (); j ++ ) {
            if ( cmp ( f[y[j - 1]], f[y[j]] ) == 0 ) {
                swap ( y[j - 1], y[j] );
            }
        }
    }
    for ( int i = 0; i < min ( x.size (), y.size () ); i ++ ) {
        int op = cmp ( f[x[i]], f[y[i]] );
        if ( op != -1 ) {
            return op;
        }
    }
    if ( x.size () > y.size () ) {
        return 1;
    }
    else if ( x.size () < y.size () ) {
        return 0;
    }
    return -1;
}

signed main () {
    freopen ( "industry.in", "r", stdin );
    freopen ( "industry.out", "w", stdout );
    ios :: sync_with_stdio ( false );
    cin.tie ( 0 ), cout.tie ( 0 );
    cin >> id;
    if ( id == 1 ) {
        cin >> n;
        for ( int i = 1; i < n; i ++ ) {
            int u, v;
            cin >> u >> v;
            tong[u] ++, tong[v] ++;
        }
        for ( int i = 1; i <= n; i ++ ) {
            if ( tong[i] >= 2 ) {
                rt = i;
                break;
            }
        }
        cin >> m;
        while ( m -- ) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector < int > ss, tt;
            if ( s == t ) {
                ss.push_back ( s );
                tt.push_back ( t );
            }
            else {
                if ( !ox ) {
                    ss.push_back ( s );
                }
                else {
                    if ( s != rt && t != rt ) {
                        ss.push_back ( s ), ss.push_back ( t ), ss.push_back ( rt );
                    }
                    else {
                        ss.push_back ( s ), ss.push_back ( t );
                    }
                }
                if ( !oy ) {
                    tt.push_back ( t );
                }
                else {
                    if ( s != rt && t != rt ) {
                        tt.push_back ( s ), tt.push_back ( t ), tt.push_back ( rt );
                    }
                    else if ( s != rt || t != rt ) {
                        tt.push_back ( s ), tt.push_back ( t );
                    }
                }
            }
            int ans = 0;
            for ( int p : ss ) {
                if ( p == rt ) {
                    for ( int q : tt ) {
                        if ( q == rt ) {
                            ans += 1 <= r;
                        }
                        else {
                            ans += 2 <= r;
                        }
                    }
                }
                else {
                    for ( int q : tt ) {
                        if ( q == p ) {
                            ans += 1 <= r;
                        }
                        else if ( q == rt ) {
                            ans += 2 <= r;
                        }
                        else {
                            ans += 3 <= r;
                        }
                    }
                }
            }
            cout << ans << '\n';
        }
    }
    else {
        cin >> n;
        for ( int i = 1; i < n; i ++ ) {
            int u, v;
            cin >> u >> v;
            g[u].push_back ( v ), g[v].push_back ( u );
            tong[u] ++, tong[v] ++;
        }
        cin >> m;
        while ( m -- ) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            mp.clear ();
            for ( int i = 1; i <= n; i ++ ) {
                f[i].clear (), siz[i].clear ();
            }
            dfs ( s, 0 );
            for ( int i = 1; i <= n; i ++ ) {
                mp[f[i]] = i;
            }
            int ans = 1;
            for ( int i = 1; i <= n; i ++ ) {
                ans += cmp ( f[i], f[t] ) == 1;
            }
            cout << ( ans <= r ) << '\n';
        }
    }
    return 0;
}