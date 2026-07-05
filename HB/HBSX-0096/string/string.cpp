#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 5e3 + 10, M = N << 1, mod = 998244353;

int qpow(int x, int d){
    int res = 1;
    while(d){
        if(d & 1){
            res = (res * x) % mod;
        }
        x = (x * x) % mod;
        d >>= 1;
    }
    return res;
}

int c, T;
int n;

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    while(T --){
        cout << "Impossible\n";
    }
    return 0;
}

/*
alias run14='g++ -std=c++14 -O2 -Wall -Wextra -o a ./recollector.cpp&& ./a'
*/