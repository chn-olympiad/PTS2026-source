#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init (int c, int t) { return; }

const int N = 550;

int mp[N][N], tot;

vector < int > all;

mt19937 rd (time (0));

vector <int> rnd (int k) {
    vector < int > ret;

    while (k --) {
        int p = rd () % all.size ();

        ret.push_back (all[p]);
        
        swap (all[p], all.back());
        all.pop_back ();
    }

    for (auto v : ret) all.push_back (v);

    return ret;
}


int opera (vector <int> &s) {
    int res = tot;
    for (auto &v : s)
        for (auto &u : s)
            if (u != v) 
                tot -= mp[u][v], mp[u][v] ^= 1, tot += mp[u][v];
    return tot - res;
}

vector < vector < int > > op;

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    for (int i = 1 ; i <= n ; i ++)
        for (int j = 1 ; j <= n ; j ++)
            mp[i][j] = 0;
    for (int i = 0 ; i < m ; i ++)
        mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1, tot ++;
    
    for (int i = 1 ; i <= p ; i ++) {
        vector <int> vec = rnd (k);

        if (opera (vec) < 0) opera (vec);
        else op.push_back (vec);

    }   

    report (tot);

    for (auto &v : op) invert (v);
}
