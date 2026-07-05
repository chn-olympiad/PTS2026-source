#include<bits/stdc++.h>
#include "starmap.h"
#define fi first
#define se second
#define pb push_back
#define fr(i,a,b) for(int i=a;i<=b;++i)
#define fd(i,a,b) for(int i=a;i>=b;--i)
using namespace std;
using ll=long long;
using ull=unsigned ll;
using ld=long double;
using pii=pair<int,int>;
template<typename T>
void chmax(T &x,T y){x=x>y?x:y;}
template<typename T>
void chmin(T &x,T y){x=x<y?x:y;}
constexpr int N=500;
void init(int c, int t)
{

}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    int ans=n*(n-1)/2;
    if(k*(k-1)/2%2==0&&(ans%2!=m%2)) --ans;
    report(ans);
}
