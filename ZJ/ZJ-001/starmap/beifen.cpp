#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define ll int
const ll inf = 1e9;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
void init(int c, int t) {
    return;
}
const ll N = 505;
ll nn;
bitset<N> e[N];
bool solve(){
    ll i,j,k,x=-1,y=-1,z=-1;
    fr(i,0,nn-1){
        fr(j,i+1,nn-1){
            if ((e[i]|e[j]).count()<nn){
                x = i, y = j;
                break;
            }
            // fr(k,j+1,nn-1){
            //     if (e[i][j]+e[i][k]+e[j][k]<=1){
            //         x = i; y = j; z = k;
            //         break;
            //     }
            // }
            // if (x!=-1) break;
        }
        if (x!=-1) break;
    }
    if (x==-1) return false;
    fr(k,0,nn-1)
        if (k!=x && k!=y && !e[x][k] && !e[y][k]){ z = k; break; }
    printf("%d %d %d\n",x,y,z);
    e[x][y].flip();
    e[y][x].flip();
    e[x][z].flip();
    e[z][x].flip();
    e[y][z].flip();
    e[z][y].flip();
    return true;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    nn = n;
    ll i,j;
    fr(i,0,n+1) e[i].reset();
    fr(i,0,n-1) e[i][i] = 1;
    fr(i,0,m-1) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    while (solve());
    ll ans = 0;
    fr(i,0,n-1) ans += e[i].count();
    ans = (ans-n)/2;
    printf("ans = %d\n",ans);
    exit(0);
}
//g++ grader.cpp starmap.cpp -o a -std=gnu++14 -O2 -static