#include <iostream>
#include <vector>
#include <map>
#include <queue>

#define ll long long
#define maxn 50007
#define M 998244353

using namespace std;

struct node{ int x , y , z , o; }dp[3007][3007][2][2];

ll C , n , m , T , tot , son[maxn][2];
string w[maxn]; string S; char c[maxn]; map< ll , ll >f , f2; queue< int >q;

ll HS( string x )
{
    ll hs = 114514;
    for( int i = 0 ; i < x.size() ; ++i ) hs = hs * 13331 + x[i];
    return hs;
}

ll get( string x )
{
    for( int i = 0 ; i < min( x.size() , S.size() ) ; ++i )
        if( x[i] < S[i] ) return 1;
        else if( x[i] > S[i] ) return 0;
    if( x.size() < S.size() ) return 1;
    else return 0;
}

ll check( string t )
{
    ll sum = 0 , o = 0;
    for( int i = 0 ; i < t.size() ; ++i ) {
        string t2 = "";
        for( int j = i ; j < t.size() ; ++j ) {
            t2 += t[j];
            if( get( t2 ) ) sum ++;
            if( t2 == S ) o = 1;
        }
    }
    return ( o && sum == m );
}
int main()
{
    freopen( "string.in" ,"r" , stdin );
    freopen( "string.out" , "w" , stdout );
    cin >> C >> T;
    while( T -- ) {
        cin >>n >>m; S = "";
        for( int i = 1 ; i <= n ; ++i ) cin >> c[i];
        for( int i = 1 ;i  <= n ; ++i ) S += c[i];
        /*
        for( int i = 1 ; i <= n ; ++i ) {
            string s = "";
            for( int j = i ; j <= n ; ++j ) {
                s += c[j];
                f[HS( s )] = 1;
            }
        }
        tot = 1; w[1] = "";
        q.push( tot ); f2[HS( w[1] )] = 1;
        while( q.size() ) {
            int x = q.front(); q.pop();
            for( int i = 0 ; i < 2 ; ++i ) {
                char c = '0' + i;
                string s = c + w[x] , to = "";
                ll hs = 114514;
                for( int i = 0 ; i < s.size() ; ++i ) {
                    hs = hs * 13331 + s[i]; to += s[i];
                    if( !f[hs] ) {
                        break;
                    }
                }
                if( !f2[HS( to )] ) {
                    f2[HS( to )] = ++tot; w[tot] = to;
                    q.push( tot );
                }
                son[x][i] = f2[HS( to )];
            }
        }*/
        if( C <= 3 ) {
            ll o = 0;
            for( int i = 1 ;i <= 15 ; ++i ) {
                for( int j = 0 ; j < ( 1 <<i ) ; ++j ) {
                    string t;
                    for( int k = 0 ; k < i ; ++k )
                        t += ( ( j & ( 1 <<k ) ) ? '1' : '0' );
                    if( !o ) {
                        if( check( t ) ) {
                            o = 1; cout <<t << "\n";
                        }
                    }
                }
            }
            if( !o ) cout <<"Impossible\n";
        }else if( C <= 12 ) {
            ll N = m + n , x , y; x = y = 0;
            for( int i = 0 ; i < S.size() ; ++i ) if( S[i] == '0' ) x ++; else y ++;
            //cout << "kkk";
            if( y == 0 ) {
                for( int i = 0 ; i <= N ; ++i )
                    for( int j = 0 ; j <= m ; ++j )
                        for( int l = 0 ; l < 2 ; ++l )
                            dp[i][j][l][0] = dp[i][j][l][1] = node{ -1 , -1 , -1 , -1 };
                dp[0][0][0][0] = node{ 0 , 0 , 0 , 0 };
                for( int i = 0 ; i <= N ; ++i )
                    for( int j = 0 ; j <= m ; ++j )
                        for( int k = 0 ; k< 2 ; ++k ) {
                            node tmp = node{ i , j , k , 0 };
                            if( dp[i][j][k][1].x >= 0 ) {
                                node tmp2 = node{ i , j , k , 1 };
                                if( j + x - 1 <= m ) dp[i + 1][j + x - 1][k][1] = tmp2;
                                dp[i][j][k][0] = tmp2;
                            }
                            if( dp[i][j][k][0].x >= 0 ) {
                                for( int l = 1 ; l <= min( x - 1 , N - i ) ; ++l ) {
                                    ll w = j + ( l < x ? l * ( l + 1 ) / 2 : ( x * ( x - 1 ) / 2 ) + ( l -x + 1 ) * ( x - 1 ) );
                                    if( w <= m ) dp[i + l + 1][w][k | ( l >= x )][0] = tmp;
                                }
                                ll w = x * ( x - 1 ) / 2;
                                dp[i + x - 1][w][1][1] = tmp;
                            }

                        }
                //return 0;
                ll pos = -1;
                for( int i = 0 ; i <= N ; ++i )
                    if( dp[i][m][1][0].x >= 0 ) {
                        pos = i; break;
                    }
              //  cout << "kkk";
                if( pos == -1 ) cout <<"Impossible\n";
                else {
                ll s1 = pos , s2 = m , s3 = 1 , s4 = 0 , lst = 1; string ans;
                while( s1 ) {
                    //cout <<lst <<" " <<" " << s1 << " " << s2 << " " << s3 <<" " <<s4 <<"\n";
                    if( lst != 1 ) ans += '1';
                 //   cout <<s1 <<" " << s2 <<" " <<s3 <<" " <<s4 <<"\n";
                    for( int i = 1 ; i <= s1 - dp[s1][s2][s3][s4].x - ( s4 != 1 ) ; ++i ) ans += '0';
                    node tmp = dp[s1][s2][s3][s4]; lst = s4;
                    s1 = tmp.x; s2 = tmp.y; s3 = tmp.z; s4= tmp.o;
                }
                string ans2 = "";
                for( int i = 0 ; i < ans.size() ; ++i )
                    if( !( i > 0 && ans[i] == '1' && ans[i - 1] == '1' ) )
                        ans2 += ans[i];
                for( int i = ( ans2[0] == '1' ) ; i < ans2.size() ; ++i ) cout <<ans2[i];
                cout <<"\n";
               // cout <<check( ans ) <<"\n";
               //return 0;
                }
            }
        }
        f.clear(); f2.clear();
        //return 0;
    }
    return 0;
}
