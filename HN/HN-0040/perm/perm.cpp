#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 3e4 + 5;

int id;
int ans[N];
map < int, int > mp[N]; // 记忆化一下

void init ( int c, int t ) {
    id = c;
}

// int query ( int l, int r ) {
//     cout << l << " " << r << '\n';
//     int x;
//     cin >> x;
//     return x;
// }

inline int ask ( int l, int r ) {
    if ( mp[l].find ( r ) != mp[l].end () ) {
        return mp[l][r];
    }
    return mp[l][r] = query ( l, r ) - 1;
}

vector < int > perm ( int n ) {
    for ( int i = 0; i < n; i ++ ) {
        mp[i].clear ();
        ans[i] = -1;
    }
    vector < pair < int, int > > v;
    mp[0][n - 1] = n - 1;
    for ( int i = 1; i < n; i ++ ) {
        if ( ask ( i, n - 1 ) != ask ( i - 1, n - 1 ) ) {
            ans[i - 1] = ask ( i, n - 1 ) + 1;
            v.push_back ( { ans[i - 1], i - 1 } );
        }
        if ( ask ( i, n - 1 ) == -1 ) {
            break;
        }
    }
    for ( int i = n - 2; i >= 0; i -- ) {
        if ( ans[i + 1] == 0 ) {
            break;
        }
        if ( ask ( 0, i ) != ask ( 0, i + 1 ) ) {
            ans[i + 1] = ask ( 0, i ) + 1;
            v.push_back ( { ans[i + 1], i + 1 } );
        }
        if ( ask ( 0, i ) == -1 ) {
            break;
        }
    }
    sort ( v.begin (), v.end () );
    // if ( id == 11 || id == 12 ) {
    //     int val = n - 1, posl = 0, posr = n - 1;
    //     while ( val >= 0 ) {
    //         if ( posl == posr ) {
    //             ans[posl] = 0;
    //             break;
    //         }
    //         else {
    //             if ( ask ( posl, posr - 1 ) == val - 1 ) {
    //                 ans[posr] = val;
    //                 val --, posr --;
    //             }
    //             else {
    //                 ans[posl] = val;
    //                 val --, posl ++;
    //             }
    //         }
    //     }
    //     vector < int > out;
    //     for ( int i = 0; i < n; i ++ ) {
    //         out.push_back ( ans[i] );
    //     }
    //     return out;
    // }
    // else {
        // int posl = n - 1, posr = n - 1; // 记录一个值域前缀的最小区间
        // for ( int i = 0; i < n; i ++ ) {
        //     if ( ask ( i, n - 1 ) < 0 ) {
        //         posl = i - 1, posr = i - 1;
        //         ans[i - 1] = 0;
        //         break;
        //     }
        // }
        // if ( posl == n - 1 ) {
        //     ans[n - 1] = 0;
        // }
        int posl, posr;
        for ( int i = 0; i < n; i ++ ) {
            if ( ans[i] == 0 ) {
                posl = posr = i;
                break;
            }
        }
        v.push_back ( { n, -1 } );
        vector < int > pos; // 还可以选填的位置
        int val = 1, cnt = 1;
        while ( posl > 0 || posr < n - 1 ) { // 依次确定每个值
            // cout << posl << " " << posr << " " << v[cnt].first << " " << v[cnt].second << '\n';
            if ( v[cnt].second < posl ) { // 应该往左边拓展
                for ( int i = posl - 1; i >= 0; i -- ) {
                    if ( ans[i] != -1 ) { // 找到了
                        for ( int j = val + 1; j < v[cnt + 1].first; j ++ ) {
                            ans[pos.back ()] = j;
                            pos.pop_back ();
                        }
                        posl = i, val = v[cnt + 1].first;
                        cnt ++;
                        break;
                    }
                    pos.push_back ( i );
                }
            }
            else {
                for ( int i = posr + 1; i < n; i ++ ) {
                    if ( ans[i] != -1 ) {
                        for ( int j = val + 1; j < v[cnt + 1].first; j ++ ) {
                            ans[pos.back ()] = j;
                            pos.pop_back ();
                        }
                        posr = i, val = v[cnt + 1].first;
                        cnt ++;
                        break;
                    }
                    pos.push_back ( i );
                }
            }
        }
        vector < int > out;
        for ( int i = 0; i < n; i ++ ) {
            out.push_back ( ans[i] );
        }
        return out;
    // }
}

// int in[N];

// int main () {
//     int n;
//     cin >> n;
//     for ( int i = 0; i < n; i ++ ) {
//         cin >> in[i];
//     }
//     id = 11;
//     vector < int > out = perm ( n );
//     for ( int i = 0; i < n; i ++ ) {
//         cout << out[i] << " ";
//     }
//     return 0;
// }