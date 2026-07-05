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
const ll N = 10;
ll n = 8;
ll d[N];
bool e[N][N];
bitset<(1<<28)> mp;
bool flag = false;
queue<ll> Q;
ll getid(){
    ll i,j,id=0;
    fr(i,1,n) fr(j,i+1,n)
        id = id*2 + e[i][j];
    return id;
}
void bfs(){
    ll i,j,k;
    ll p[6];
    mp[getid()] = 1, Q.push(getid());
    while (!Q.empty()){
        ll id = Q.front(); Q.pop();
        // printf("id = %d, mp = %lld\n",id,(ll)mp[id]);
        rfr(i,n,1) rfr(j,n,i+1){
            e[i][j] = e[j][i] = id&1, id >>= 1;
        }
        
        fr(p[0],1,n) fr(p[1],p[0]+1,n) fr(p[2],p[1]+1,n) fr(p[3],p[2]+1,n) fr(p[4],p[3]+1,n) fr(p[5],p[4]+1,n){
        // fr(i,1,n) fr(j,i+1,n) fr(k,j+1,n){
            fr(i,0,5) fr(j,i+1,5) e[p[i]][p[j]] ^= 1, e[p[j]][p[i]] ^= 1;
            // e[i][j] ^= 1;
            // e[j][i] ^= 1;
            // e[i][k] ^= 1;
            // e[k][i] ^= 1;
            // e[j][k] ^= 1;
            // e[k][j] ^= 1;
            ll to = getid();
            printf("%lld %lld %lld %lld %lld %lld\n",p[0],p[1],p[2],p[3],p[4],p[5]);
            if (__builtin_popcount(to)<3){
                printf("%lld\n",__builtin_popcount(to));
            }
            if (!to){
                printf("OK\n");
                exit(0);
            }
            if (!mp[to]){
                // printf("to = %lld , mp[to] = %lld\n",to,(ll)mp[to]);
                mp[to] = 1, Q.push(to);
            }
            fr(i,0,5) fr(j,i+1,5) e[p[i]][p[j]] ^= 1, e[p[j]][p[i]] ^= 1;
        }
        // if (Q.empty()) printf("!!\n");
    }
}
void dfs(){
    ll i,j,k,id=0;
    fr(i,1,n) fr(j,i+1,n)
        id = id*2 + e[i][j];
    if (!id){
        printf("OK\n");
        flag = true;
        return ;
    }
    printf("id = %lld\n",id);
    if (mp[id]) return ;
    mp[id] = true;
    fr(i,1,n) fr(j,i+1,n) fr(k,j+1,n){
        e[i][j] ^= 1;
        e[j][i] ^= 1;
        e[i][k] ^= 1;
        e[k][i] ^= 1;
        e[j][k] ^= 1;
        e[k][j] ^= 1;
        dfs();
        if (flag){
            return ;
        }
        e[i][j] ^= 1;
        e[j][i] ^= 1;
        e[i][k] ^= 1;
        e[k][i] ^= 1;
        e[j][k] ^= 1;
        e[k][j] ^= 1;
    }
}
int main(){
    memset(e,0,sizeof(e));
    mp.reset();
    e[1][2] = e[2][1] = 1;
    e[3][4] = e[4][3] = 1;
    e[5][6] = e[6][5] = 1;
    e[7][8] = e[8][7] = 1;
    bfs();
    // dfs();
    if (flag) printf("OKOK\n");
    else printf("NO!\n");
    return 0;
}
//g++ baoli.cpp -o b -O2 -Wall