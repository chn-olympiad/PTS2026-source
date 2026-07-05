//Believe Yourself.Believe It.
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
#define fi first
#define se second
#define mp make_pair
#define debug1(x) cerr<<(#x)<<"="<<(x)<<" "
#define debug2(x) cerr<<(#x)<<"="<<(x)<<"\n"
template<class T>
inline void operator += (vector<T>&pa,const T &pb){pa.emplace_back(pb);}
#include "starmap.h"
void init(int c, int t){

}
constexpr int maxn=510;
bool b[maxn][maxn];
int ask[1<<18],idx[19];
vector<vector<int>>opt;
void clear(int n){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            b[i][j]=0;
        }
    }
    opt.clear();
}
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
int ld(int l,int r){return (int)(rnd()%(r-l+1)+l);}
ll ld(ll l,ll r){return (ll)(rnd()%(r-l+1)+l);}
int det[19],dtot=0;
inline int calc(int S,int k){
    if(__builtin_popcount(S)!=k)return 0;
    // debug1(S);debug2(k);
    dtot=0;
    for(int i=1;i<=18;i++){
        if((S>>(i-1))&1){
            det[++dtot]=idx[i];
        }
    }
    sort(det+1,det+dtot+1);
    int ans=0;
    for(int i=1;i<=dtot;i++){
        for(int j=i+1;j<=dtot;j++){
            //i j
            ans+=(b[det[i]][det[j]]?-1:1);
        }
    }
    return ans;
}
inline void getin(int S,int k){
    vector<int>pos;
    for(int i=1;i<=18;i++){
        if((S>>(i-1))&1){
            pos+=idx[i];
        }
    }
    // assert(pos.size()==k);
    sort(pos.begin(),pos.end());
    for(int i=0;i<(int)pos.size();i++){
        for(int j=i+1;j<(int)pos.size();j++){
            b[pos[i]][pos[j]]^=1;
        }
    }
    opt+=pos;
}
inline int finalnum(int n){
    int ans=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            ans+=b[i][j];
        }
    }
    return ans;
}
inline void getout(){
    for(auto pos:opt){
        // for(int p:pos)debug1(p);
        // debug2("");
        invert(pos);
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    clear(n);
    for(int i=0;i<m;i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        b[u[i]][v[i]]=1;
    }
    if(n<=18){
        for(int S=1;S<(1<<n);S++)ask[S]=S;
        for(int i=1;i<=n;i++)idx[i]=i;
    }
    int cnt=0;
    while(1){
        int tot;
        if(n<=18)tot=(1<<n)-1;
        else{
            for(int i=1;i<=18;i++)idx[i]=ld(1,n);
            tot=600;
            for(int i=1;i<=tot;i++)ask[i]=ld(1,(1<<18)-1);
        }
        pii maxval=mp(0,0);
        for(int i=1;i<=tot;i++){
            maxval=max(maxval,mp(calc(ask[i],k),i));
        }
        // debug1(ask[maxval.se]);
        // debug2(calc(ask[maxval.se],k));
        // debug2(finalnum(n));
        if(!maxval.fi)break;
        getin(ask[maxval.se],k);
        cnt++;
        if(cnt==p)break;
    }
    report(finalnum(n));
    getout();
}
/*
g++ -std=gnu++14 -Wall -Wextra -Wshadow -Wconversion -fsanitize=address,undefined grader.cpp code.cpp -o code
*/