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

const LL N = 210, K = 3010;

LL id, t;
LL n, k;
string s;

void subsolveA(){
    rep(b, n, 15) rep(st, 0, (1 << b) - 1){
        string t;
        rep(i, 0, b - 1) t += (char)('0' + ((st >> i) & 1));
        bool flag = false;
        rep(i, 0, sz(t) - n) if(t.substr(i, n) == s){
            flag = true;
            break;
        }
        if(!flag) continue;
        LL c = 0;
        rep(i, 0, sz(t) - 1) rep(j, 1, sz(t) - i){
            string tt = t.substr(i, j);
            if(tt > s) break;
            c += (tt < s);
        }
        if(c == k){
            cout << t <<endl;
            return;
        }
    }
    puts("Impossible");
}

LL d[K];
LL pre[K];
#define dsum(l, r) (((l) + (r)) * ((r) - (l) + 1) / 2)
void subsolveB(){
    auto f = [&](LL x) -> LL {
        if(n == 1) return 0;
        if(x < n) return dsum(1, x);
        //[1,x-n+1] (n-1) [x-n+2,x] (n-1...1)
        else return (x - n + 1) * (n - 1) + dsum(1, n - 1);
    };
    if(k < f(n)){
        puts("Impossible");
        return;
    }
    // rep(j, 1, 70) printf("f(%lld)=%lld\n", j, f(j));
    d[0] = 0;
    pre[0] = -1;
    rep(i, 1, k){
        d[i] = INF;
        LL j = 1;
        while(f(j) <= i){
            LL cur = d[i - f(j)] + j + (f(j) < i);
            if(d[i] > cur) d[i] = cur, pre[i] = j;
            j++;
        }
    }
    if(d[k] == INF){
        puts("Impossible");
        return;
    }
    LL x = k;
    while(x){
        cir(pre[x]) putchar('0');
        x -= f(pre[x]);
        if(x) putchar('1');
    }
    puts("");
}

void subsolveC(){
    LL mi = INF;
    PII mii;
    rep(pre, 0, k) rep(suf, 0, k){
        LL cur = 0;
        cur += dsum(n + suf + 1, n + suf + pre);
        cur += n - 1;
        cur += dsum(suf + 1, suf + n - 1);
        cur += dsum(1, suf);
        if(cur == k && mi > pre + suf + n){
            mi = pre + suf + n;
            mii = {pre, suf};
        }
        if(cur > k) break;
    }
    if(mi == INF){
        puts("Impossible");
        return;
    }
    LL pre = mii.fir, suf = mii.sec;
    cir(pre) putchar('0');
    cir(n) putchar('1');
    cir(suf) putchar('0');
    puts("");
}

void solve(){
    rd(id), rd(t);
    cir(t){
        rd(n), rd(k);
        cin >> s;
        
        if(id == 0){ subsolveC(); continue; }
        if(id <= 3) subsolveA();
        else if(id <= 6) subsolveB();
        else if(id <= 9) subsolveC();
    }
}

int main(){
    // freopen("D:\\day1\\string\\string3.in", "r", stdin);  //std=
    // freopen("1.out", "w", stdout);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    
    solve();
    return 0;
}
