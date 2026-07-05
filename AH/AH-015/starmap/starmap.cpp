#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
struct mybitset{
    vector<uint64_t> b;
    void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
    void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
    int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
    void clear(){for(auto &x:b)x=0;}
    void operator^=(const mybitset &B) {
        for (size_t i = 0; i < b.size(); i++)
            b[i] ^= B.b[i];
    }
    int count() {
        int r = 0;
        for (size_t i = 0; i < b.size(); i++)
            r += __builtin_popcountll(b[i]);
        return r;
    }
    mybitset operator&(const mybitset A)const{
        mybitset res;
        res.b.resize(b.size());
        for(int i=0;i<b.size();i++)res.b[i]=b[i]&A.b[i];
        return res;
    }
}f;
vector<mybitset> b;
mt19937 rnd(199583);
vector<vector<int>> vec,tmpvec;
map<vector<int>,int> mp;
int id[510];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    b.clear();b.resize(n);for(int i=0;i<n;i++)b[i].b.resize((n+63)>>6);f.b.resize((n+63)>>6);
    for(int i=0;i<m;i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        b[u[i]-1].set(v[i]-1);
    }
    for(int i=1;i<=n;i++)id[i]=i;
    int B=1000000,mx=0;vec.clear();tmpvec.clear();
    while(B--){
        for(int i=1;i<=k;i++)
            swap(id[i],id[rnd()%(n-i+1)+i]);
        f.clear();
        for(int i=1;i<=k;i++)f.set(id[i]-1);
        int s=0;
        for(int i=0;i<n;i++)
            if(f.ask(i)){
                f.reset(i);
                s+=(b[i]&f).count();
            }
        if(s<k*(k-1)/2||s>=k*(k-1)/2&&(rnd()%8==0)){
            f.clear();
            for(int i=1;i<=k;i++)f.set(id[i]-1);
            vector<int> tmp;
            for(int i=0;i<n;i++)
                if(f.ask(i)){
                    tmp.push_back(i+1);
                    f.reset(i);
                    b[i]^=f;
                }
            vec.push_back(tmp);
        }
        int r=0;
        for(int i=0;i<n;i++)r+=b[i].count();
        if(r>mx){
            mx=r;
            tmpvec=vec;
        }
    }
    vec=tmpvec;
    mp.clear();
    for(auto tmp:vec)mp[tmp]^=1;
    report(mx);
    for(auto tmp:vec)if(mp[tmp])invert(tmp),mp[tmp]=0;
}