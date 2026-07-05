#include <bits/stdc++.h>
#define int long long

using namespace std;

int id, t, n, m, flag;
vector < int > res, ans;
deque < int > a, b;

void dfs ( int x ) {
    if ( flag ) {
        return ;
    }
    if ( x == n - m + 1 ) {
        if ( a == b ) {
            ans = res, flag = 1;
        }
        return ;
    }
    if ( a.size () >= 2 ) {
        int p1 = a[0], p2 = a[1];
        a.pop_front (), a.pop_front ();
        a.push_back ( p1 ^ p2 );
        res.push_back ( 1 );
        dfs ( x + 1 );
        res.pop_back ();
        a.pop_back ();
        a.push_front ( p2 ), a.push_front ( p1 );
        if ( flag ) {
            return ;
        }
        p1 = a[a.size () - 1], p2 = a[a.size () - 2];
        a.pop_back (), a.pop_back ();
        a.push_front ( p1 ^ p2 );
        res.push_back ( 2 );
        dfs ( x + 1 );
        res.pop_back ();
        a.pop_front ();
        a.push_back ( p2 ), a.push_back ( p1 );
        if ( flag ) {
            return ;
        }
    }
}

signed main () {
    freopen ( "night.in", "r", stdin );
    freopen ( "night.out", "w", stdout );
    ios :: sync_with_stdio ( false );
    cin.tie ( 0 ), cout.tie ( 0 );
    cin >> id >> t;
    while ( t -- ) {
        cin >> n >> m;
        if ( m <= 1 ) {
            int sum0 = 0, sum1 = 0;
            for ( int i = 1; i <= n; i ++ ) {
                int x;
                cin >> x;
                sum0 ^= x;
            }
            for ( int i = 1; i <= m; i ++ ) {
                int x;
                cin >> x;
                sum1 ^= x;
            }
            if ( sum0 != sum1 ) {
                cout << "No\n";
            }
            else {
                cout << "Yes\n";
                for ( int i = 1; i <= n - m; i ++ ) {
                    cout << 1 << " ";
                }
                cout << '\n';
            }
        }
        else {
            a.clear (), b.clear (), flag = 0, res.clear (), ans.clear ();
            for ( int i = 1; i <= n; ++ i ) {
                int x;
                cin >> x;
                a.push_back ( x );
            }
            for ( int i = 1; i <= m; ++ i ) {
                int x;
                cin >> x;
                b.push_back ( x );
            }
            dfs ( 1 );
            if ( flag ) {
                cout << "Yes\n";
                for ( int x : ans ) {
                    cout << x << " ";
                }
                cout << '\n';
            }
            else {
                cout << "No\n";
            }
        }
    }
    return 0;
}