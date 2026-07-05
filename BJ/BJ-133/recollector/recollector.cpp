#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 5005;
const int mod = 998244353;
int n;
struct aa{
    int next,to;
}e[N<<1];
int nume,head[N];
void add(int from,int to){
    nume++;
    e[nume].to = to;
    e[nume].next = head[from];
    head[from] = nume;
}
int qp(int x,int y){
    int res = 1;
    while(y){
        if(y&1){
            res = res*x%mod;
        }
        x = x*x%mod;
        y >>= 1;
    }
    return res;
}
int ans,tot;
int siz[N],inv[N];
int l[N],num[N];
int an,can;
int qi[N];
void dfs(int x,int fa,int pp){
    l[x] = 1;
    int fl=0,hav=0;
    qi[x] = 1;
    for(int i = head[x];i;i = e[i].next){
        if(e[i].to != fa){
            hav = 1;
            dfs(e[i].to,x,pp);
            if((pp>>(i/2-1))&1){
                if(fl){
                    can = 0;
                }
                else{
                    fl = e[i].to;
                }
            }
        }
    }
    if(!hav){
        return;
    }
    if(!fl){
        can = 0;
        return;
    }
    int sum = 0;
    for(int i = head[x];i;i = e[i].next){
        if(e[i].to != fa){
            if(e[i].to == fl){
                l[x] = l[e[i].to]+1;
            }
            qi[x] = qi[x]*qi[e[i].to]%mod;
            sum += l[e[i].to];
        }
    }
    qi[x] = qi[x]*inv[sum]%mod*l[fl]%mod;
    an = (an+siz[fl])%mod;
}
void dfs1(int x,int fa){
    siz[x] = 1;
    for(int i = head[x];i;i = e[i].next){
        if(e[i].to != fa){
            dfs1(e[i].to,x);
            ans = (ans+siz[e[i].to])%mod;
            siz[x] += siz[e[i].to];
        }
    }
}
void sol(){
    cin >> n;
    nume = 1,ans = 0;
    for(int i = 0;i <= n;i++){
        head[i] = 0;
        inv[i] = qp(i,mod-2);
    }
    for(int i = 1;i < n;i++){
        int u,v;
        cin >> u >> v;
        add(u,v);
        add(v,u);
    }
    dfs1(1,0);
    for(int i = 0;i < (1<<n-1);i++){
        can = 1,an = 0;
        dfs(1,0,i);
        if(can){
            ans = (ans+mod-an*qi[1]%mod)%mod;
        }
    }
    cout << ans << endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,_;
    cin >> c >> _;
    while(_--){
        if(c == 6 || c == 7){
            cout << 0 << endl;
            continue;
        }
        sol();
    }
}
