#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
bool MBG;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(a) ((int)((a).size()))
#define all(a) (a).begin(),(a).end()
#define pii pair<int,int>
#define x first
#define y second
#define exc(e) if(e)continue;
#define stop(e) if(e)break;
#define ret(e) if(e)return;
#define deb(v) cerr<<#v<<'='<<(v)<<"; "
#define debl(v) cerr<<#v<<'='<<(v)<<";\n"
#define inf ((long long)(1.1e18))
#define ll long long
template<typename T>bool Min(T &x,T y){return x>y?x=y,1:0;}
template<typename T>bool Max(T &x,T y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,int y){x=x+y<mod?x+y:x+y-mod;}
int fpm(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*ans*x%mod;return ans;}


void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vec<int> p(n,-1),A(n,-1),B(n,-1);
    int pos=0;
    A[n-1]=n;
    for(int i=n-2;~i;i--){
        A[i]=query(0,i);
        if(A[i]==0){
            pos=i+1;
            break;
        }
    }
    p[pos]=0;
    for(int i=1;i<=pos;i++){
        B[i]=query(i,n-1);
    }
    A[n-1]=n;
    B[0]=n;
    for(int i=pos+1;i<n;i++){
        if(A[i]!=A[i-1]){
            p[i]=A[i-1];
        }
    }
    for(int i=0;i<pos;i++){
        if(B[i]!=B[i+1]){
            p[i]=B[i+1];
        }
    }
    vec<int> occ(n,0);
    vec<int> S;
    for(int i=0;i<n;i++){   
        if(p[i]!=-1)occ[p[i]]=1;
    }
    for(int i=n-1;~i;i--){
        if(!occ[i])S.eb(i);
    }
    vec<pii> T;
    for(int i=0;i<n;i++){
        if(p[i]==-1){
            T.eb(i>pos?A[i]:B[i],i);
        }
    }
    sort(all(T));
    for(auto [v,i]:T){
        if(p[i]==-1){
            p[i]=S.back();
            S.pop_back();
        }
    }
    return p;
}
