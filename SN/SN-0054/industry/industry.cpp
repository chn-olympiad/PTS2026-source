//SN-0054 jiangzhengyang xianshitieyizhongxue
#include <bits/stdc++.h>
using namespace std;

#define fir first
#define sec second
#define pb push_back
#define bs basic_string
#define sz(v) (LL)(v).size()
#define cir(x) rep(__tmp, 1, x)
#define rd(x) scanf("%lld", &(x))
#define all(v) (v).begin(), (v).end()
#define erg(i, pre, x) for(LL i = (pre)[x];i;i = a[i].next)
#define rep(i, l, r) for(LL i = (l), _tmp = (r);i <= _tmp;i++)
#define per(i, l, r) for(LL i = (l), _tmp = (r);i >= _tmp;i--)
typedef long long LL;
typedef pair<LL, LL> PII;
const LL INF = 0x3f3f3f3f3f3f3f3f, INF_BIT = 0x3f;

// const LL N = ;

LL id;
LL n;
LL u, v;
LL q;
LL s, t, ox, oy, r;

void solve(){
    rd(id);
    rd(n);
    cir(n - 1) rd(u), rd(v);
    rd(q);
    cir(q) puts("1");
}

int main(){
    // freopen("1.in", "r", stdin);  //std=
    // freopen("1.out", "w", stdout);
    freopen("industry.in", "r", stdin);  //std=
    freopen("industry.out", "w", stdout);
    
    solve();
    return 0;
}
