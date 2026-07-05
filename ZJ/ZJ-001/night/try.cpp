#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll inf = 1e18;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w = 1; n = 0; char ch = getchar();
    while (!isdigit(ch) && ch!=EOF){
        if (ch=='-') w = -1;
        ch = getchar();
    }
    while (isdigit(ch) && ch!=EOF){
        n = n*10 + ch-'0';
        ch = getchar();
    }
    n *= w;
}
const ll N = 255;
ll n,m;
ll a[N], b[N], c[N], d[N];
bool f[N][N];
bool check(ll fa,ll fb){
    ll i,j,k;
    fr(i,1,n) c[i] = a[(i+fa-1)%n+1], c[i] ^= c[i-1];
    // fr(i,1,n) printf("%lld ",c[i]);
    // putchar('\n');
    fr(i,1,m) d[i] = b[(i+fb-1)%m+1];
    memset(f,false,sizeof(f));
    f[0][0] = 1;
    fr(i,1,m){
        fr(j,0,n){
            fr(k,0,j-2){
                if (f[i-1][k] && (c[j]^c[k])==d[i]){
                    f[i][j] = true;
                    break;
                }
            }
            // if (f[i][j]) printf("%lld %lld\n",i,j);
        }
    }
    return f[m][n];
}
void work(){
    ll i,j,l,r,va=0,vb=0;
    read(n), read(m);
    fr(i,1,n) read(a[i]), va ^= a[i];
    fr(i,1,m) read(b[i]), vb ^= b[i];
    if (va!=vb){
        printf("No\n");
        return ;
    }
    if (n==m){
        printf("Yes\n\n");
        return ;
    }
    fr(i,1,n) fr(j,0,0){
        if (check(i,j)){ 
            // printf("%lld\n",i);
            printf("Yes\n\n"); return ;
        }
    }
    // fr(l,1,n) fr(r,l,n)
        // if (sol.solve(l,r)) return ;
    printf("No\n");
}
int main(){
    freopen("night2.in","r",stdin);
    freopen("night.out","w",stdout);
    ll i, cid,qt; read(cid), read(qt);
    while (qt--) work();
    return 0;
}
//g++ night.cpp -o a -Wall -O2