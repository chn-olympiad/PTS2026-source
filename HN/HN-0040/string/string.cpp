#include <bits/stdc++.h>
#define int long long

using namespace std;

const int N = 4005;

int id, t, n, k;
int f[N][N], pre[N][N];
string s;

inline bool check ( string op ) {
    int cnt = 0;
    for ( int i = 0; i < op.size (); ++ i ) {
        cnt += s == op.substr ( i, s.size () );
    }
    if ( !cnt ) {
        return false;
    }
    cnt = 0;
    for ( int i = 0; i < op.size (); ++ i ) {
        for ( int j = 1; j <= op.size () - 1 - i + 1; ++ j ) {
            cnt += ( op.substr ( i, j ) < s );
            if ( cnt > k ) {
                break;
            }
        }
        if ( cnt > k ) {
            break;
        }
    }
    return cnt == k;
}

inline bool check2 ( string s ) {
    for ( char c : s ) {
        if ( c == '1' ) {
            return false;
        }
    }
    return true;
}

inline int calc ( int len ) {
    if ( len >= s.size () ) {
        return ( s.size () - 1 ) * ( 2 * len - ( s.size () - 1 ) + 1 ) / 2;
    }
    else {
        return len * ( len - 1 ) / 2 + len;
    }
}

signed main () {
    freopen ( "string.in", "r", stdin );
    freopen ( "string.out", "w", stdout );
    ios :: sync_with_stdio ( false );
    cin.tie ( 0 ), cout.tie ( 0 );
    cin >> id >> t;
    while ( t -- ) {
        cin >> n >> k;
        cin >> s;
        if ( n <= 15 && k <= 200 ) {
            int flag = 0;
            for ( int len = 1; len <= 15; len ++ ) {
                for ( int i = 0; i < ( 1 << len ); ++ i ) {
                    string op = "";
                    for ( int j = 0; j < len; ++ j ) {
                        char c = ( i >> j & 1 ) + '0';
                        op.push_back ( c );
                    }
                    if ( check ( op ) ) {
                        cout << op << '\n';
                        flag = 1;
                        break;
                    }
                }
                if ( flag ) {
                    break;
                }
            }
            if ( !check2 ( s ) && !flag ) {
                cout << "Impossible\n";
            }
            else if ( !flag ) {
                if ( n == 1 ) {
                    if ( !k ) {
                        cout << "0\n";
                    }
                    else {
                        cout << "Impossible\n";
                    }
                    continue;
                }
                string op = "";
                if ( k < s.size () * ( s.size () - 1 ) / 2 - 1 + n ) {
                    cout << "Impossible\n";
                    continue;
                }
                memset ( f, 0x3f, sizeof ( f ) );
                f[0][0] = 0;
                for ( int i = 0; i < 80; i ++ ) {
                    for ( int j = 0; j <= k; j ++ ) {
                        for ( int l = 0; ; l ++ ) {
                            if ( j + calc ( l ) > k ) {
                                break;
                            }
                            if ( !i && l < s.size () ) {
                                continue;
                            }
                            if ( f[i][j] + l + 1 < f[i + 1][j + calc ( l )] ) {
                                f[i + 1][j + calc ( l )] = f[i][j] + l + 1;
                                pre[i + 1][j + calc ( l )] = l;
                            }
                        }
                    }
                }
                int i = 80, j = k;
                while ( i ) {
                    if ( pre[i][j] ) {
                        op = '1' + op;
                        for ( int l = 1; l <= pre[i][j]; l ++ ) {
                            op = '0' + op;
                        }
                        j -= calc ( pre[i][j] ), i --;
                    }
                    else {
                        i --;
                    }
                }
                if ( op.back () == '1' ) {
                    op.pop_back ();
                }
                cout << op << '\n';
            }
        }
        else if ( check2 ( s ) ) {
            if ( n == 1 ) {
                if ( !k ) {
                    cout << "0\n";
                }
                else {
                    cout << "Impossible\n";
                }
                continue;
            }
            string op = "";
            if ( k < s.size () * ( s.size () - 1 ) / 2 - 1 + n ) {
                cout << "Impossible\n";
                continue;
            }
            memset ( f, 0x3f, sizeof ( f ) );
            f[0][0] = 0;
            for ( int i = 0; i < 80; i ++ ) {
                for ( int j = 0; j <= k; j ++ ) {
                    for ( int l = 0; ; l ++ ) {
                        if ( j + calc ( l ) > k ) {
                            break;
                        }
                        if ( !i && l < s.size () ) {
                            continue;
                        }
                        if ( f[i][j] + l + 1 < f[i + 1][j + calc ( l )] ) {
                            f[i + 1][j + calc ( l )] = f[i][j] + l + 1;
                            pre[i + 1][j + calc ( l )] = l;
                        }
                    }
                }
            }
            int i = 80, j = k;
            while ( i ) {
                if ( pre[i][j] ) {
                    op = '1' + op;
                    for ( int l = 1; l <= pre[i][j]; l ++ ) {
                        op = '0' + op;
                    }
                    j -= calc ( pre[i][j] ), i --;
                }
                else {
                    i --;
                }
            }
            if ( op.back () == '1' ) {
                op.pop_back ();
            }
            cout << op << '\n';
        }
    }
    return 0;
}