#include<bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define mp make_pair
#define fi first
#define se second

using namespace std;

inline void read(int &x){
    x=0;int f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+(c-'0');c=getchar();}
    x*=f;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x==0)return ;
    write(x/10);putchar(x%10+'0');
}
inline void print(int x){write(x);putchar('\n');}

const int N = 1e6 + 10, mod = 998244353;

int fac[N], inv[N], ifac[N];

int qpow(int a, int b){
    int res = 1;
    while(b){
        if(b & 1) res = res * a % mod;
        b >>= 1;a = a * a % mod;
    }
    return res;
}

void init(){
    fac[0] = inv[0] = ifac[0] = 1;
    for(int i = 1; i < N; i++) fac[i] = fac[i - 1] * i % mod;
    ifac[N - 1] = qpow(fac[N - 1], mod - 2);
    for(int i = N - 2; i >= 0; i--) ifac[i] = ifac[i + 1] * (i + 1) % mod;
}

int C(int n, int m){
    if(n < 0 || m < 0 || n < m) return 0;
    return fac[n] * ifac[m] % mod * ifac[n - m] % mod;
}

int n, m;

signed main(){
    read(n);
    print(n);
    return 0;
}
//20260307