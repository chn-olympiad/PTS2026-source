#include <iostream>
#include <vector>
#include <algorithm>
#include "perm.h"
using namespace std;
using i64 = long long;
using u64 = unsigned long long;

const int N = 3e4 + 10;
const int M = 12;
int opt;
int p[M];
int cnt[N], nw;
int mex[M][M];

void init(int c, int t) {
    return void();
}

void debug(vector <int> v) {
    for(auto i : v) cout << i << ' ';
    cout << '\n';
    return void();
}

vector <int> perm(int n) {
    if(n <= 10) {
        for(int i = 1; i <= n; i++) for(int j = i; j <= n; j++) mex[i][j] = query(i - 1, j - 1);
        for(int i = 1; i <= n; i++) p[i] = i - 1;
        do {
            bool flag = 1;
            for(int l = 1; l <= n && flag; l++) {
                for(int i = 0; i <= n; i++) cnt[i] = 0, nw = 0;
                for(int r = l; r <= n; r++) {
                    cnt[p[r]] = 1;
                    while(cnt[nw]) nw++;
                    if(nw != mex[l][r]) {
                        flag = 0;
                        break;
                    }
                }
            }
            if(flag) {
                vector <int> ans;
                for(int i = 1; i <= n; i++) ans.push_back(p[i]);
                //debug(ans);
                return ans;
            }
        } while(next_permutation(p + 1, p + n + 1));
    }
    vector <int> ans;
    for(int i = 0; i < n; i++) ans.push_back(i);
    //debug(ans);
    return ans;
}
// g++ perm.cpp grader.cpp -o perm -O2 -static -std=gnu++14
/*
0 1
6
4 2 3 5 0 1
*/
/*
0 10
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
10 
9 8 7 6 5 4 3 2 1 0
*/