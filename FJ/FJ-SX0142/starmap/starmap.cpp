#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t){}

bitset<505> bs[505]; int now[505];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
    for(int i = 1; i <= n; i++) bs[i].reset();
    for(int i = 0; i < m; i++) bs[u[i]].set(v[i]), bs[v[i]].set(u[i]), now[min(u[i], v[i])]++;
    if(!(k & 1)){
        int t = n * (n - 1) / 2;
        if(!(k & 3) && ((t ^ m) & 1)) t--;
        report(t);
    }else{
        bitset<505> tmp; tmp.reset();
        int t = n * (n - 1);
        for(int i = 1; i <= n; i++) tmp ^= bs[i];
        for(int i = 1; i <= n; i++) if(!((tmp[i] ^ n) & 1)) t--;
        t >>= 1;
        if(!((k ^ 1) & 3) && ((t ^ m) & 1))
            if(t == n * (n - 1) / 2) t -= 3; else t--;
        report(t);
    }
}
