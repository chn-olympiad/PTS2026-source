#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ld long double
#define N (int)(5e2 + 5)
#define M (int)(1.3e5 + 5)
#define inf (int)(1e9)
#define mod (int)(1e9 + 7)
#define qwe(i, l, r) for(int i = l; i <= r; i++)
#define ewq(i, r, l) for(int i = r; i >= l; i--)
#define P pair<int, int>
#define MP make_pair
#define fi first
#define se second
using namespace std;
int Case;
inline int read(){
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || '9' < ch){
        f = ch == '-' ? -f : f;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9'){
        x = (x << 1) + (x << 3) + (ch ^ 48);
        ch = getchar();
    }
    return x * f;
}
vector<int>G[N];
void init(int c, int t){Case = c;}
void starmap(int n, int m, int k, int p, vector<int>u, vector<int>v){
    qwe(i, 0, m - 1) G[u[i]].push_back(v[i]), G[v[i]].push_back(u[i]);
    report(n * (n - 1) >> 1);
}
/*

Makka pakka :D
*/
