#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,m,k,p;
const int N = 505;
int ru[N];
int num[N][N];
void init(int cc, int tt) {
    c = cc,t = tt;
    return;
}
vector<vector<int> >an;
int ans;
bool good(int x){
    int s = 0;
    for(int i = 1;i <= n;i++){
        if((x>>i-1)&1)
        for(int j = 1;j <= n;j++){
            if((x>>j-1)&1){
                if(i != j)
                s += (num[i][j]?-1:1);
            }
        }
    }
    return s>0;
}
void sol(int x){
    vector<int>nw;
    for(int i = 1;i <= n;i++){
        if((x>>i-1)&1){
            nw.push_back(i);
            for(int j = 1;j <= n;j++){
                if((x>>j-1)&1){
                    if(i == j)continue;
                    num[i][j] ^= 1;
                }
            }
        }
    }
    an.push_back(nw);
}
void starmap(int nn, int mm, int kk, int pp, std::vector<int> u,std::vector<int> v) {
    n = nn,m = mm,k = kk,p = pp;
    ans = 0;
    memset(num,0,sizeof(num));
    memset(ru,0,sizeof(ru));
    an.clear();
    an.resize(0);
    if(k == 2){
        for(int i = 0;i < m;i++){
            num[u[i]][v[i]] = num[v[i]][u[i]] = 1;
        }
        for(int i = 1;i <= n;i++){
            for(int j = i+1;j <= n;j++){
                if(!num[i][j]){
                    an.push_back(vector<int>{i,j});
                }
            }
        }
        report(n*(n-1)/2);
        for(auto i:an){
            invert(i);
        }
        return;
    }
    if(k == 3){
        for(int i = 0;i < m;i++){
            ru[u[i]]++,ru[v[i]]++;
            num[u[i]][v[i]] = num[v[i]][u[i]] = 1;
            ans++;
        }
        for(int i = 1;i <= p;i++){
            bool fl = 1;
            for(int j = 1;j <= n;j++){
                if(ru[j] < n-2){
                    fl = 1;
                    int x=0,y=0;
                    for(int k = 1;k <= n;k++){
                        if(k == j) continue;
                        if(!num[j][k]){
                            if(!x){
                                x=k;
                            }
                            else{
                                y=k;
                            }
                        }
                    }
                    ru[j] += 2;
                    ru[x]++;
                    ru[y]++;
                    ru[x] -= (num[x][y]?1:-1);
                    ru[y] -= (num[x][y]?1:-1);
                    ans += 2-(num[x][y]?1:-1);
                    num[x][y] ^= 1,num[y][x] ^= 1;
                    num[j][x] = num[j][y] = num[x][j] = num[y][j] = 1;
                    an.push_back(vector<int>{j,x,y});
                }
            }
            if(!fl){
                break;
            }
        }
        report(ans);
        for(auto i:an){
            invert(i);
        }
        return;
    }
    if(n <= 18){
        for(int i = 0;i < m;i++){
            num[u[i]][v[i]] = num[v[i]][u[i]] = 1;
        }
        for(int i = 1;i <= p;i++){
            bool fl = 1;
            for(int j = 0;j < (1<<n);j++){
                if(__builtin_popcount(j) == k && good(j)){
                    fl = 1;
                    sol(j);
                }
            }
            if(!fl){
                break;
            }
        }
        for(int i = 1;i <= n;i++){
            for(int j = i+1;j <= n;j++){
                ans += num[i][j];
            }
        }
        report(ans);
        for(auto i:an){
            invert(i);
        }
        return;
    }
}
