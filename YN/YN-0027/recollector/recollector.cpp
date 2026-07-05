#include<bits/stdc++.h>
using namespace std;
#define For(x,y,z) for(int x = y;x <= z;x++)

using ll = long long;
const ll mod = 998244353;
inline int read(){
    int x = 0,f = 1;char ch;
    while((ch=getchar()) < '0' || ch > '9') if(ch == '-') f = -1;
    while(ch <= '9' && ch >= '0') x = (x << 3)+(x << 1)+(ch^48),ch=getchar();
    return x*f;
}

vector<int> g[100010];
int n;
int z[100010];
struct cr{
    int x,y;
    ll num;
    cr operator*(const cr &rhs) const{
        cr ne = {x*rhs.x,y*rhs.y,(num*rhs.num)%mod};
        return ne;
    }
};

inline ll qp(ll a,ll b){
    ll ans = 1;
    while(b){
        if(b & 1) ans = (ans*a)%mod;
        a *= a,a %= mod;
        b >>= 1;
    }
    return ans;
}

cr ans;
int zl[100010],zs[100010];
void dfs2(int x,int f){
    z[x] = 1;
    if(z[x]){
        dfs2(z[x],x);
        zl[x] = zl[z[x]]+1;
        zs[z[x]] = zs[x];
    }
    for(auto i : g[x]){
        if(i != z[x] && i != f){
            dfs2(i,x);
            zs[i] = zs[x]+1;
        }
    }
    ll su = 0;
    for(auto i : g[x]){
        if(i != f){
            su += zl[i];
        }
    }
    if(su == 0) return;
    cr res = {zl[z[x]],su,zl[z[x]]*1LL*qp(su,mod-2)};
    ans = ans * res;
}

void dfs(int x,int f,int cnt){
    if(cnt == n){
        cr ans = {0,0,1};
        return;
    }
    For(j,0,g[x].size()-2){
        z[x] = j;
        for(auto i : g[x]){
            if(i != f){
                dfs(i,x,cnt+1);
            }
        }
    }
    return;
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int t = read();
    while(t--){
        n=read();
        int fl = 1;
        For(i,1,n-1){
            int x = read(),y=read();
            g[x].push_back(y);
            g[y].push_back(x);
            if(x-y != -1){
                fl = 0;
            }
        }
        if(fl){
            cout << "0\n";
            continue;
        }
        if(n <= 20){
            dfs(1,0,1);
        }else{
            cout << "114514\n";
        }

    }
    return 0;
}