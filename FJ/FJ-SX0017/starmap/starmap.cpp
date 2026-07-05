#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}
// int n, m, K, p;
const int N = 510;
bool mp[N][N], OPT[N][N];
vector<int> tmp, P, Q, S;
#define pii pair<int, int>
vector<vector<int> > opt;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    auto ciallo = [&](){
        opt.clear();
        for(int i = 1; i <= n; ++i)
            for(int j = 1; j <= n; ++j)
                mp[i][j] = (i < j), OPT[i][j] = 0;
        P.clear(), Q.clear(), S.clear();
    };
    ciallo();
    for(int i = 0; i < m; ++i){
        if(u[i] > v[i]) swap(u[i], v[i]);
        mp[u[i]][v[i]] ^= 1;
    }
    if(k == 2){
        report(n * (n - 1) / 2);
        for(int i = 1; i <= n; ++i)
            for(int j = i + 1; j <= n; ++j)
                if(mp[i][j])
                    invert({i, j});
        return ;
    }
    if(k == 3){
        for(int i = 2; i <= n; ++i)
            for(int j = i + 1; j <= n; ++j){
                if(!mp[i][j]) continue;
                OPT[i][j] ^= 1;
                mp[1][i] ^= 1;
                mp[1][j] ^= 1;
                // opt.push_back({i, j});
            }
        int last = 0, ans = 0;
        for(int i = 2; i <= n; ++i){
            if(!mp[1][i]) continue;
            if(last){
                ++ans;
                OPT[last][i] ^= 1;
                // opt.push_back({last, i});
                last = 0;
            }
            else
                last = i;
        }
        // cerr << ans << ' ' << n * (n - 1) / 2 << '\n';
        report(n * (n - 1) / 2 - ans - (last != 0));
        for(int i = 2; i <= n; ++i)
            for(int j = i + 1; j <= n; ++j){
                if(!OPT[i][j]) continue;
                invert({i, j, 1});
            }
        // for(auto o : opt){
        //     invert({o[0], o[1], 1});
        // }
        return ;
    }
    auto calc = [&](const vector<int> v){
        // assert((int)v.size() == 4);
        tmp.clear();
        for(int j = 1; (int)tmp.size() < k - 2; ++j){
            // assert(j <= n);
            if(j == v[0] || j == v[1] || j == v[2] || j == v[3]) continue;
            tmp.push_back(j);
        }
        for(int i = 0; i < 4; ++i){
            int x = v[i], y = v[(i + 1) % 4];
            tmp.push_back(x), tmp.push_back(y);
            invert(tmp);
            tmp.pop_back(), tmp.pop_back();
        }
    };
    // auto check = [&](){
    //     int ans = m;
    //     // for(int i = 1; i <= n; ++i)
    //     //     for(int j = 1; j <= n; ++j)
    //     //         cout << mp[i][j] << " \n"[j == n];
    //     // puts("");
    //     report(m);
    //     calc({1, 2, 3, 4});
    // };
    // check();
    // return ;
    for(int i = 3; i <= n; ++i)
        for(int j = i + 1; j <= n; ++j){
            if(!mp[i][j]) continue;
            OPT[i][j] ^= 1;
            // opt.push_back({1, 2, i, j});
            mp[1][2] ^= 1;
            mp[2][i] ^= 1;
            mp[i][j] ^= 1;
            mp[1][j] ^= 1;
        }
    for(int i = 3; i <= n; ++i){
        if(mp[1][i] && mp[2][i]) S.push_back(i);
        else{
            if(mp[1][i]) P.push_back(i);
            if(mp[2][i]) Q.push_back(i);
        }
    }
    // cout << P.size() << ' ' << Q.size() << ' ' << S.size() << ' ' << mp[1][2] << '\n';
    for(; S.size() >= 2; S.pop_back()){
        int x = S.back(), y; S.pop_back(), y = S.back();
        OPT[x][y] ^= 1;
        OPT[y][x] ^= 1;
        // opt.push_back({1, 2, x, y});
        // opt.push_back({1, 2, y, x});
    }
    int ans = 0;
    while(P.size() + Q.size() >= 2){
        if(P.empty()){
            if(Q.size() == 2) break;
            int x, y;
            P.push_back(x = Q.back());
            Q.pop_back();
            P.push_back(y = Q.back());
            Q.pop_back();
            OPT[x][y] ^= 1;
            OPT[y][x] ^= 1;
        }
        if(Q.empty()){
            if(P.size() == 2) break;
            int x, y;
            Q.push_back(x = P.back());
            P.pop_back();
            Q.push_back(y = P.back());
            P.pop_back();
            OPT[x][y] ^= 1;
            OPT[y][x] ^= 1;
        }
        OPT[Q.back()][P.back()] ^= 1;
        // opt.push_back({2, 1, P.back(), Q.back()});
        mp[1][2] ^= 1;
        ++ans;
        P.pop_back(), Q.pop_back();
    }
    // while(Q.size() >=)
    if(!S.empty()){
        int x = S.back();
        // if(P.empty() && Q.empty()) ans += 2;
        if(!P.empty()){
            OPT[x][P.back()] ^= 1;
            // opt.push_back({1, 2, x, P.back()});
            mp[1][2] ^= 1;
            P.pop_back();
        }
        else
            ++ans;
        if(!Q.empty()){
            OPT[Q.back()][x] ^= 1;
            // opt.push_back({1, 2, Q.back(), x});
            mp[1][2] ^= 1;
            Q.pop_back();
        }
        else
            ++ans;
    }
    // cout << P.size() << ' ' << Q.size() << ' ' << ans << '\n';
    report(n * (n - 1) / 2 - (ans + mp[1][2] + P.size() + Q.size()));
    auto Invert = [&](){
        int cnt = 0;
        for(int i = 1; i <= n; ++i)
            for(int j = 1; j <= n; ++j){
                if(!OPT[i][j]) continue;
                // assert(i != j);
                cnt += 4;
                // cerr << cnt << ' ' << p << endl;
                if(cnt >= p) return ;
                calc({1, 2, i, j});
            }
        for(auto o : opt){
            calc(o);
        }
    };
    Invert();
}
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && ./starmap