#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N = 505;
bool ok[N][N];

inline void Floyd(int n) {
    for(int k = 1 ; k <= n ; ++ k)
        for(int i = 1 ; i <= n ; ++ i)
            for(int j = 1 ; j <= n ; ++ j)
                ok[i][j] |= ok[i][k] | ok[k][j];

    return ;
}

void init(int c, int t) {
    return ;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for(int i = 1 ; i <= n ; ++ i)
        fill(ok[i] + 1, ok[i] + 1 + n, false);

    for(int i = 0 ; i < m ; ++ i)
        ok[u[i]][v[i]] = ok[v[i]][u[i]] = true;

    if(k == 3) {
        int cnt = 0, ans = 0;
        vector<vector<int> > Ans;

        for(int i = 1 ; i <= n ; ++ i)
            for(int j = 1 ; j <= n ; ++ j)
                for(int k = 1 ; k <= n ; ++ k) {
                    if(cnt == p) goto place;
                    if(i == j || i == k || j == k || ok[i][j] || ok[i][k] || ok[j][k]) continue ;

                    ++ cnt;
                    Ans.push_back({i, j, k});
                    ok[i][j] = ok[j][i] = ok[i][k] = ok[k][i] = ok[j][k] = ok[k][j] = true;
                }

        for(int i = 1 ; i <= n ; ++ i)
            for(int j = 1 ; j <= n ; ++ j)
                for(int k = 1 ; k <= n ; ++ k) {
                    if(cnt == p) goto place;
                    
                    int sum = ok[i][j] + ok[i][k] + ok[j][k];

                    if(i == j || i == k || j == k || sum < 2) continue ;

                    ++ cnt;
                    Ans.push_back({i, j, k});
                    ok[i][j] ^= 1, ok[j][i] ^= 1, ok[i][k] ^= 1, ok[k][i] ^= 1, ok[j][k] ^= 1, ok[k][j] ^= 1;
                }

        place:;

        for(int i = 1 ; i <= n ; ++ i)
            for(int j = i + 1 ; j <= n ; ++ j)
                if(ok[i][j]) ++ ans;

        report(ans);

        for(auto i : Ans) {
            // cerr << i.size() << '\n';
            // for(auto j : i)
            //     cerr << j << ' ';
            // cerr << endl;

            invert(i);
        }

        return ;
    }
}