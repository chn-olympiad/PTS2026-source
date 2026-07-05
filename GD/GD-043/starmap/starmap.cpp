#include<bits/stdc++.h>
#include "starmap.h"

using namespace std;

#define LL long long
#define Pir pair<LL, pair<LL, LL> >

const int N = 20, M = 1e6, K = 3e5;
int nn, kk, ppc[1 << N], e[N][N], A[K];
int am, ct, Sid, dis[M], lst[M], Lst[M], mx;
bitset<160> bs, a[K], Bs[M];
map<Pir, int> mp;
vector<int> awa[M];

int du[505]; 

inline Pir getid(){
    LL a = 0, b = 0, c = 0;
    for(int i = 0; i < 64; ++i)
        if(bs[i]) a |= (1ll << i);
    for(int i = 64; i < 128; ++i)
        if(bs[i]) b |= (1ll << (i - 64));
    for(int i = 128; i < 160; ++i)
        if(bs[i]) c |= (1ll << (i - 128));
    return {a, {b, c}};
}

inline void bfs(){
    queue<bitset<160> > q;
    q.push(bs); lst[0] = -1;
    while(!q.empty()){
        bs = q.front(); q.pop();
        int now = dis[mp[getid()]], Now = mp[getid()];
        for(int i = 1; i <= am; ++i){
            bs ^= a[i];
            if(mp[getid()] <= 0){
                mp[getid()] = ++Sid;
                if(bs.count() > ct) ct = bs.count(), mx = Sid;
                q.push(bs);
                dis[Sid] = now + 1, lst[Sid] = i, Lst[Sid] = Now;
            } 
            bs ^= a[i];
        }
    }
}
void init(int c, int t){
    for(int i = 1; i < 1 << N; ++i) ppc[i] = ppc[i >> 1] + (i & 1);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
    nn = n, kk = k;
    for(int i = 0; i < 1 << nn; ++i){
        if(ppc[i] == kk){
            a[++am].reset();
            A[am] = i;
            for(int j = 1, ct = 0; j < nn; ++j){
                for(int k = j + 1; k <= nn; ++k){
                    if(((i >> (j - 1)) & 1) && ((i >> (k - 1)) & 1)) a[am].set(ct);
                    ++ct;
                }
            }
        }
    }  
    
    for(int i = 1; i <= nn; ++i) 
        for(int j = 1; j <= nn; ++j){
            e[i][j] = 0;
        }
    for(int i = 0; i < m; ++i) e[u[i]][v[i]] = 1;
    
    bs.reset();
    for(int i = 1, ct = 0; i < nn; ++i)
        for(int j = i + 1; j <= nn; ++j){
            if(e[i][j]) bs.set(ct);
            ++ct;
        }

    mp.clear(), Sid = 0, ct = mx = 0;
    bfs();
    report(ct);
    int now = mx;
    while(1){
        if(lst[now] == -1) break;
        vector<int> qwq;
        for(int i = 1; i <= nn; ++i) if((A[lst[now]] >> (i - 1)) & 1) qwq.push_back(i);
        invert(qwq);
        now = Lst[now];
    }
}
// void report(int c){

// }
// void invert(std::vector<int> s);
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static