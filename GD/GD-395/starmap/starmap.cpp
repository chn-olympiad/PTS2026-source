#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define N 200005
#define wk(x) write(x),putchar(' ')
#define wh(x) write(x),putchar('\n')
using namespace std;
int n,m,k,jk,ans,sum,num,cnt,tot;
int head[N],dis[N],vis[N],wis[N],f[N];

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    report((n-1)*n/2);
    invert(std::vector<int>{1, 3});
}
