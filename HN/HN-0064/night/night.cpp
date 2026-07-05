#include<bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define mp make_pair
#define fi first
#define se second
#define pb push_back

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
inline void print(int x){if(x==0)putchar('0');else write(x);putchar('\n');}

const int N = 300, mod = 998244353;

int a[N], n, m, b[N], fl;
int d[N], t[N], g[N];

void dfs(int x){
    if(x > n - m){
        for(int i = 1; i <= n; i++) d[i] = a[i];
        for(int i = 1, st = n; i < x; i++){
            if(t[i] == 1){
                for(int i = 3; i <= st; i++) g[i - 2] = d[i];
                g[st - 1] = d[1] ^ d[2];
                for(int i = 1; i < st; i++) d[i] = g[i];st--;
            }
            else{
                for(int i = 1; i <= st-2; i++) g[i+1] = d[i];
                g[1] = d[st-1] ^ d[st];
                for(int i = 1; i < st; i++) d[i] = g[i];st--;
            }
        }
        for(int i = 1; i <= m; i++) if(d[i] != b[i]) return ;
        fl=1;return ;
    }
    t[x] = 1;dfs(x + 1);if(fl) return ;
    t[x] = 2;dfs(x + 1);if(fl) return ;
}

void solve(){
    read(n);read(m);int sxor=0,dxor=0;
    for(int i = 1; i <= n; i++) read(a[i]),sxor^=a[i];
    for(int i = 1; i <= m; i++) read(b[i]),dxor^=b[i];
    if(sxor != dxor){printf("No\n");return ;}
    if(m == 1){
        printf("Yes\n");
        for(int i = 1; i <= n - m; i++) cout<<1<<' ';cout<<endl;
        return ;
    }
    fl = 0;
    dfs(1);
    if(!fl){printf("No\n");return ;}
    printf("Yes\n");
    for(int i = 1; i <= n - m; i++) cout<<t[i]<<' ';cout<<endl;
    return ;
}

signed main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t;read(c);read(t);
    while(t--) solve();
    return 0;
}
//20260307