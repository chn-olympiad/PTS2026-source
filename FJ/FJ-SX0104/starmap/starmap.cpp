#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int n, k;
long long gen[1000002], one = 1;
int pp[1000002][22];
int gtot;
int p[102];
long long ji[202];
vector<int> jii[202];
void ini(int pos,int cnt){
    if(cnt != k-(n-pos+1)) {
        if(pos == n){
            long long S = 0;
            for(int j=1;j<=k;j++) pp[gtot+1][j] = p[j];
            for(int j=1;j<=k;j++){
                for(int o=j+1;o<=k;o++){
                    S |= one << ((n-1 + n-p[j]) * p[j] / 2 - (n-p[j]-(p[o]-p[j])) - 1);
                }
            } 
            gen[++gtot] = S;
            return;
        }
        ini(pos+1, cnt);
    }
    if(cnt < k){
        p[++cnt] = pos;
        if(pos == n) {
            long long S = 0;
            for(int j=1;j<=k;j++) pp[gtot+1][j] = p[j];
            for(int j=1;j<=k;j++){
                for(int o=j+1;o<=k;o++){
                    S |= one << ((n-1 + n-p[j]) * p[j] / 2 - (n-p[j]-(p[o]-p[j])) - 1);
                }
            } 
            gen[++gtot] = S;
            return;
        }
        ini(pos+1, cnt);
    }
}

void init(int c,int t){

}
int popcount(long long s){
    int cnt = 0;
    while(s){
        cnt++;
        s -= s & (-s);
    }
    return cnt;
}

void starmap(int N,int m,int K,int p,std::vector<int> u,std::vector<int> v){
    n = N;
    k = K;
    gtot = 0;
    ini(1, 0);

    long long now = 0;
    for(int i=0;i<m;i++){
        int U = u[i], V = v[i];
        if(U > V) swap(U, V);
        now |= 1ll << ((n-1 + n-U) * U / 2 - (n-U-(V-U)) - 1);
    }
    //std::cout << gtot << endl;
    //for(int i=0;i<=gtot;i++){
    //    std::cout << gen[i] << ' ';
    //}
    //std::cout << endl;
    //std::cout << now << endl;

    vector<int> I;
    for(int i=1;i<=gtot;i++){
        while(I.size()) I.pop_back();
        I.push_back(i);
        for(int j=(n+1)*n/2;j>=0;j--){
            if((gen[i] >> j) & 1){
                if(ji[j] == 0) {
                    ji[j] = gen[i];
                    for(int k=0;k<I.size();k++)
                        jii[j].push_back(I[k]);
                    break;
                }
                else {
                    gen[i] ^= ji[j];
                    for(int k=0;k<jii[j].size();k++)
                        I.push_back(jii[j][k]);
                }
            }
        }
    }
    for(int i=0;i<=n*(n+1)/2;i++){
        sort(jii[i].begin(), jii[i].end());
        for(int j=0;j+1<jii[i].size();j++){
            if(jii[i][j] == jii[i][j+1]) {
                jii[i][j] = -1;
                jii[i][j+1] = -1;
            }
        }
    }
    //for(int i=0;i<=n*(n+1)/2;i++) cout << ji[i] << ' ';
    //cout << endl; 

    long long ret = 0;
    for(int i=0;i<1<<((n+1)*n/2+1);i++){
        long long S = 0;
        for(int j=0;j<=(n+1)*n/2;j++){
            if((i >> j) & 1) {
                S ^= ji[j];
            }
        }
        //cout << S << endl;
        if(popcount(S^now) > popcount(ret)){
            ret = S^now;
        }
    }

    report(popcount(ret));

    for(int i=0;i<1<<((n+1)*n/2+1);i++){
        long long S = 0;
        for(int j=0;j<=(n+1)*n/2;j++){
            if((i >> j) & 1) {
                S ^= ji[j];
            }
        }
        if(popcount(S^now) == popcount(ret)){
            vector<int> Ans;
            for(int j=0;j<k;j++) Ans.push_back(0);
            for(int j=0;j<=(n+1)*n/2;j++){
                if((i >> j) & 1) {
                    //cout << j << endl;
                    for(int o1=0;o1<jii[j].size();o1++){
                        if(jii[j][o1] == -1) continue;
                        for(int o2=1;o2<=k;o2++) Ans[o2-1] = pp[jii[j][o1]][o2];
                        invert(Ans);
                    }
                }
            }
            return;
        }
    }
}


/*

g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

*/