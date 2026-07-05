#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
template<typename T>
void chmax(T &x,T y){
    if(x<y) x=y;
}
template<typename T>
void chmin(T &x,T y){
    if(x>y) x=y;
}
namespace Solve{
    struct Bitset {
        std::vector<uint64_t> b;
        Bitset(int n) {b.resize((n + 63) >> 6);}
        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
        void operator^=(const Bitset &B) {
            for (size_t i = 0; i < b.size(); i++)
                b[i] ^= B.b[i];
        }
        int count()const{
            int r=0;
            for(size_t i=0;i<b.size();i++)
                r+=__builtin_popcountll(b[i]);
            return r;
        }
    };
    const int N=505;
    int C;
    int n,m,k,p;
    vector<int> u,v;
    vector<Bitset> G,tmp,best,G1;
    vector<vector<int>> subsets;
    mt19937 rnd(947947947); // fixed seed, not random i think
    void precalc(){
        subsets.clear();
        vector<int> p(n);
        fill(p.begin(),p.begin()+k,1);
        if(n<=18||k<=3){
            do{
                vector<int> vec;
                for(int i=0;i<n;i++){
                    if(p[i]) vec.push_back(i+1);
                }
                subsets.push_back(vec);
            }while(prev_permutation(p.begin(),p.end()));
        }
        else{
            for(int i=1;i<=5000;i++){
                shuffle(p.begin(),p.end(),rnd);
                vector<int> vec;
                for(int i=0;i<n;i++){
                    if(p[i]) vec.push_back(i+1);
                }
                subsets.push_back(vec);
            }
        }
    }
    void change(const vector<int> &s){
        Bitset F(n);
        for (int i = 0; i < k; i++){
            F.set(s[i] - 1);
        }
        for (int i = 0; i < n; i++)
            if (F.ask(i)) {
                F.reset(i);
                G[i] ^= F;
            }
    }
    int count(const vector<Bitset> &vec){
        int cnt=0;
        for(int i=0;i<n;i++)
            cnt+=vec[i].count();
        return cnt;
    }
    set<vector<int>> ans,bestans;
    void SA(){
        int res=count(G);
        int mm=subsets.size();
        double T=10000,eps=1e-5,at=0.98;
        best=G;
        bestans=ans;
        while(T>eps){
            T*=at;
            int i=rnd()%mm;
            tmp=G;
            auto &cur=subsets[i];
            change(cur);
            int t=count(tmp);
            if(t>res){
                if(ans.count(cur)) ans.erase(cur);
                else ans.insert(cur);
                best=G; res=t; bestans=ans;
            }
            else if(exp((t-res)/T)>(rnd()%1000000)/1000000.){
                if(ans.count(cur)) ans.erase(cur);
                else ans.insert(cur);
            }
            else G=tmp;
        }
        G=best;
        ans=bestans;
    }
    void main(){
        ans.clear();
        precalc();
        G.assign(n,n);
        for(int i=0;i<m;i++){
            G[u[i]-1].set(v[i]-1);
        }
        int maxn=0;
        G1=G;
        for(int T=1;T<=5;T++){
            G=G1;
            shuffle(subsets.begin(),subsets.end(),rnd);
            for(const auto &cur:subsets){
                tmp=G;
                change(cur);
                if(count(tmp)<count(G)){
                    if(ans.count(cur)) ans.erase(cur);
                    else ans.insert(cur);
                }
                else G=tmp;
            }
            if(count(G)>maxn){
                maxn=count(G);
                bestans=ans;
                if(maxn==n*(n-1)/2) break;
            }
        }
        // SA();
        report(maxn);
        if(bestans.size()>p) return ;
        for(auto &vec:bestans) invert(vec);
    }
}
void init(int c,int t){
    Solve::C=c;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    Solve::n=n; Solve::m=m;
    Solve::k=k; Solve::p=p;
    Solve::u=u; Solve::v=v;
    Solve::main();
}