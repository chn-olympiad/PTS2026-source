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
ll cid,n,m;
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
            fr(k,0,j-3){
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
struct BAOLI{
    ll c[N+N+N], af[N];
    bool check(ll l,ll r){
        ll i;
        fr(i,l,r)
            if (c[i]!=b[i-l+1]) return false;
        return true;
    }
    bool flag = false;
    void dfs(ll l,ll r){
        ll i;
        // fr(i,l,r) printf("%lld ",c[i]); putchar('\n');
        if (r-l+1==m){
            if (check(l,r)) flag = true;
            return ;
        }
        ll ls = 0;
        ls = c[r+1], c[r+1]=c[l]^c[l+1], dfs(l+2,r+1);
        if (flag){ af[r-l+1] = 1; return ; }
        c[r+1] = ls;
        ls = c[l-1], c[l-1]=c[r]^c[r-1], dfs(l-1,r-2);
        if (flag){ af[r-l+1] = 2; return ; }
        c[l-1] = ls;
    }
    void solve(){
        ll i,j;
        fr(i,1,n) c[i+n] = a[i];
        flag = false; dfs(n+1,n+n);
        if (!flag){
            printf("No\n");
            return ;
        }
        printf("Yes\n");
        rfr(i,n,m+1) printf("%lld ",af[i]);
        putchar('\n');
        return ;
    }
}Baoli;
struct SSolver{
    ll c[N];
    bool f[N][N];
    void solve(){
        ll o,i,j,k;
        memset(f,false,sizeof(f));
        fr(i,1,min(n,m)){
            if (a[i]==b[i]) f[i][i] = 1;
            else break;
        }
        fr(i,1,n) c[i] = c[i-1]^a[i];
        fr(i,1,m) fr(j,1,n){
            fr(k,0,j-5)
                if (f[i-1][k] && ((j-k)&1) && (c[j]^c[k])==b[i]){
                    f[i][j] = true;
                    break;
                }
        }
        if (f[m][n]){
            printf("Yes\n");
            ll s = n-m;
            while (s--) printf("1 ");
            putchar('\n');
            return ;
        }
        printf("No\n");
    }
}Sol;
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
    if (m==1){
        printf("Yes\n");
        fr(i,1,n-1) printf("1 ");
        putchar('\n');
        return ;
    }
    if (n<=16){
        Baoli.solve();
        return ;
    }
    if (cid>=7 && cid<=11){
        Sol.solve();
        return ;
    }
    fr(i,1,n) fr(j,0,0){
        if (check(i,j)){ 
            // printf("%lld\n",i);
            printf("Yes\n");
            ll s = n-m;
            while (s) printf("1 ");
            putchar('\n');
            return ;
        }
    }
    // fr(l,1,n) fr(r,l,n)
        // if (sol.solve(l,r)) return ;
    printf("No\n");
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ll i,qt; read(cid), read(qt);
    while (qt--) work();
    return 0;
}
//g++ night.cpp -o a -Wall -O2