#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define ll int

void init(int c, int t) {
    return;
}

const int N = 5e2 + 86;
bool a[N][N];
vector<tuple<ll , ll , ll> > ans;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if(k != 3){
        report(n * (n - 1) / 2);
        return ;
    }
    ans.clear();
    memset(a , 0 , sizeof a);
    for(ll i = 0 ;i < m;i++){
    	a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
	}

    for(ll t = 1, last = m;;t++){
        for(ll i = 1;i <= n;i++){
            for(ll j = i + 1;j <= n;j++){
                for(ll k = j + 1 , cnt;k <= n;k++){
                    cnt = a[i][j] + a[i][k] + a[j][k]; // be canceled
                    if(3 - cnt > cnt){
                        a[i][j] ^= 1 , a[i][k] ^= 1 , a[j][k] ^= 1;
                        m = m - cnt + a[i][j] + a[i][k] + a[j][k];
                        ans.emplace_back(i , j , k);
                    }
                }
            }
        }
        if(last == m) break;
        last = m;
    }
    report(m);
    if(ans.size() > p) return ;
    for(auto[i , j , k] : ans){
        invert(vector<int>{i , j , k});
    }
}
