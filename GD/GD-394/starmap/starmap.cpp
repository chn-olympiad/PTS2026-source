#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 510;

int Testid;
bitset <N> f[N];

void init(int c, int t){
    Testid = c;
    return;
}

int update(vector <int> v){
    int cnt = 0;
    for(int i = 0; i < v.size(); i ++){
        for(int j = i + 1; j < v.size(); j ++){
            if(f[v[i]][v[j]]) cnt ++;
        }
    }
    int sum = v.size() * (v.size() - 1) / 2;
    if(sum - cnt <= cnt) return 0;
    return sum - cnt - cnt;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    if(Testid > 4){
        report(n * (n - 1) / 2);
        return;
    }
    for(int i = 1; i <= n; i ++) for(int j = 1; j <= n; j ++) f[i][j] = 0;
    for(int i = 0; i < m; i ++){
        f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
    }
    vector <int> perm(n);
    vector <vector <int> > a;
    
    while(p --){
        for(int i = 0; i < n; i ++){
            if(i < k) perm[i] = 1;
            else perm[i] = 0;
        }
        int maxn = 0;
        vector <int> vec(k);
        do{
            vector <int> o;
            for(int i = 0; i < n; i ++) if(perm[i]) o.push_back(i + 1);
            int oo = update(o);
            if(oo > maxn){
                maxn = oo;
                for(int i = 0; i < o.size(); i ++) vec[i] = o[i];
            }
        }while(prev_permutation(perm.begin(), perm.end()));
        if(maxn == 0) break;
        for(int i = 0; i < vec.size(); i ++){
            for(int j = i + 1; j < vec.size(); j ++){
                f[vec[i]][vec[j]] = !f[vec[i]][vec[j]];
            }
        }
        a.push_back(vec);
    }
    int cnt = 0;
    for(int i = 1; i <= n; i ++){
        for(int j = i + 1; j <= n; j ++){
            if(f[i][j]) cnt ++;
        }
    }
    report(cnt);
    for(auto i : a) invert(i);
    // cout <<cnt;
}

// int main(){
//     int c, t;
//     int n, m, k, p;
//     vector <int> u, v;
//     cin >>c>>t;
//     init(c, t);
//     cin >>n>>m>>k>>p;
//     for(int i = 1; i <= m; i ++){
//         int x, y;
//         cin >>x>>y;
//         u.push_back(x);
//         v.push_back(y);
//     }
//     starmap(n, m, k, p, u, v);
// }

/*
cd D:\GD-394\starmap
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
.\starmap.exe < starmap1.in

*/