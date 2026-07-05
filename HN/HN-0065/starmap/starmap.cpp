#include "starmap.h"
#include<bits/stdc++.h>
#define f(i , l , r) for(int i = l;i <= r;i ++)
#define d(i , l , r) for(int i = r;i >= l;i --)
#define pii pair<int , int>
#define fi first
#define sc second
#define lowbit(x) ((x) & -(x))
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout)
using namespace std;
void init(int c, int t) {
    return;
}
const int N = 1e6 + 10;
int d[N];
void starmap(int n, int m, int k, int p, std::vector<int> u , std::vector<int> v) {
    for(int x : u)d[x] ++;
    for(int x : v)d[x] ++;
    int ans = 0;
    f(i , 1 , n)if(n - d[i] - 1 & 1)ans ++;
    report(n * (n - 1) / 2 - ans * (k & 1));
}
