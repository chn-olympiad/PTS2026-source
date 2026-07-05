#include <iostream>
#include <vector>
#include <algorithm>
#include <bitset>
#include "starmap.h"
using namespace std;
using i64 = long long;
using u64 = unsigned long long;

const int N = 500 + 10;

void init(int c, int t) {
    return void();
}

bitset <N> bs[N];
vector <pair<pair<int, int>, int> > ans; 

void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v) {
    // cout << "Starmap!\n";
    if(k == 3) {
        int newm = m, newp = p;
        for(int i = 1; i <= n; i++) bs[i].reset();
        for(int i = 0; i < m; i++) bs[u[i]][v[i]] = bs[v[i]][u[i]] = 1;
        for(int t = 1; t <= 10 && newp; t++) {
            for(int i = 1; i <= n; i++) {
                for(int j = i + 1; j <= n; j++) {
                    for(int k = j + 1; k <= n; k++) {
                        int tmp = bs[i][j] + bs[j][i] + bs[i][k] + bs[k][i] + bs[j][k] + bs[k][j];
                        newm -= tmp;
                        if(6 - tmp > tmp && newp) {
                            newp--;
                            ans.push_back(make_pair(make_pair(i, j), k));
                            bs[i][j] = bs[i][j] ^ 1;
                            bs[j][i] = bs[j][i] ^ 1;
                            bs[i][k] = bs[i][k] ^ 1;
                            bs[k][i] = bs[k][i] ^ 1;
                            bs[j][k] = bs[j][k] ^ 1;
                            bs[k][j] = bs[k][j] ^ 1;
                        }
                        tmp = bs[i][j] + bs[j][i] + bs[i][k] + bs[k][i] + bs[j][k] + bs[k][j];
                        newm += tmp;
                        if(!newp) break;
                    }
                    if(!newp) break;
                }
                if(!newp) break;
            }
        }
        report(newm / 2);
        for(int i = 0; i < ans.size(); i++) {
            int u = ans[i].first.first, v = ans[i].first.second, w = ans[i].second;
            //invert(vector <int> {u, v, w});
        }
        ans.clear();

    } else {
        report(n * (n - 1) / 2);
    }
    return void();
}

/*
0 1
4 2 2 20
1 2
2 3

g++ starmap.cpp grader.cpp -o starmap -O2 -static -std=gnu++14
*/