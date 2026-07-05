#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 510;
bool in[N][N],f[N];
vector<int> w;
queue<vector<int> > ans;
void init(int c , int t){
    return ;
}
void starmap(int n , int m , int k , int p , vector<int> u , vector<int> v){
    for(int i = 1;i <= n;i ++)
        for(int j = 1;j <= n;j ++)in[i][j] = false;
    w.clear();
    int num = 0;
    for(int i = 0;i < m;i ++){
        in[u[i]][v[i]] = in[v[i]][u[i]] = true;
        num ++;
    }
    for(int i = 0;i < (1 << n);i ++){
        int cnt = 0;
        for(int j = i;j;j = j >> 1){
            if(j & 1)cnt ++;
        }
        if(cnt == k)w.push_back(i);
    }
    for(int i = 1;i <= p;i ++){
        int maxx = -666,r = 0;
        for(int j = 0;j < w.size();j ++){
            int now = w[j],cnt = 0;
            for(int t = 1;t <= n;t ++)f[t] = false;
            for(int t = now,k = 1;t;t = t >> 1,k ++){
                if(t & 1)f[k] = true;
            }
            for(int a = 1;a <= n;a ++){
                if(!f[a])continue;
                for(int b = a + 1;b <= n;b ++){
                    if(!f[b])continue;
                    if(!in[a][b])cnt ++;
                    else cnt --;
                }
            }
            if(cnt > maxx){
                maxx = cnt;
                r = now;
            }
        }
        if(maxx > 0){
            num += maxx;
            vector<int> u;
            for(int t = r,k = 1;t;t  = t >> 1,k ++){
                if(t & 1)u.push_back(k);
            }
            ans.push(u);
            for(int a = 0;a < u.size();a ++){
                for(int b = a + 1;b < u.size();b ++){
                    in[u[a]][u[b]] = in[u[b]][u[a]] = !in[u[a]][u[b]];
                }
            }
        }
        else break;
    }
    report(num);
    while(!ans.empty()){
        invert(ans.front());
        ans.pop();
    }
}