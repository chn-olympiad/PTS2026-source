#include<bits/stdc++.h>
#define rep(i, l, r) for(int i(l);i<=(r);++i)
#define per(i, r, l) for(int i(r);i>=(l);--i)
#define print(a) cerr<<#a<<"="<<(a)<<endl
using namespace std;

const int N = 3010;
const int inf = 0x3f3f3f3f;
using ll = long long;

namespace sub1{

    int n, k;
    char s[N];
    int f[N],pre[N];


    inline ll calc(int len){
        int up = min(len, n-1);
        return 1ll * up * (len + 1) - 1ll * (1 + up) * up / 2;
    }

    void solve(){
        scanf("%d%d%s",&n,&k,s);
        if(calc(n) > k){
            puts("Impossible");
            return ;
        }
        memset(f, 0x3f, sizeof f);
        memset(pre, -1, sizeof pre);
        int lim = n;
        for(int i = n; calc(i) <= k; ++i)f[calc(i)] = i, lim = i;
        for(int i = 1; i <= k; ++i){
            for(int j = 1; j <= lim; ++j){
                ll tmp = calc(j);
                if(tmp > i || !tmp)break;
                if(f[i-tmp] == inf)continue;
                if(f[i] > f[i-tmp] + 1 + j){
                    f[i] = f[i-tmp] + 1 + j;
                    pre[i] = i-tmp;
                }
            }
        }
        if(f[k] == inf)puts("Impossible");
        else{
//            int ck = 0;


            int sp = 0;
            int cur = k;
            vector<int> rec;
            while(1){
                if(pre[cur] == -1){
                    int ct = f[cur];
//                    ck += calc(ct);
                    sp = ct;
//                    if(!ct)assert(0);
                    break;
                }
                int ct = f[cur] - f[pre[cur]] - 1;
                rec.emplace_back(ct);
//                if(!ct)assert(0);
//                ck += calc(ct);
                cur = pre[cur];
            }


            while(sp--)putchar('0');
            for(int x : rec){
                putchar('1');
                int t = x;
                while(t--)putchar('0');
            }
            puts("");


        }
    }
}

namespace sub2{


    int n, k;
    char s[N];


    void solve(int T){


        while(T--){
            scanf("%d%d%s",&n,&k,s);
            ll mch = 0;
            ll con = (1 << n)-1;
            ll ans = -1, lans = 0;
            per(i, n-1, 0)mch = mch << 1 | (s[i] == '1');
            for(int len = n; len <= 15; ++len){
                for(int st = 0; st < (1 << len); ++st){

                    bool flag = false;
                    for(int i = len-n; ~i; --i)
                        if((st >> i & con) == mch){ flag = true; break; }
                    if(!flag)continue;

                    int ct = 0;
                    for(int i = 0;i<len;++i){
                        int pre = ct;
                        for(int j=i,it=0;j<len;++j,++it){
                            if((s[it]^48) > (st >> j & 1)){
                                ct += len-j;
                                break;
                            }
                            else if((s[it]^48) < (st >> j & 1)){
                                break;
                            }else if(it < n-1)++ct;
                            else break;
                        }
                    }
                    if(ct == k)ans = st, lans = len;
                    if(~ans)break;
                }
                if(~ans)break;
            }

//                    assert(st == 12 && len == 6);


            if(~ans){
                rep(i, 0, lans-1)putchar((ans >> i & 1) ? '1' : '0');
                puts("");
            }else{
                puts("Impossible");
            }
        }
    }
}


int main(){
//    freopen("string.in","r",stdin);
//    freopen("string.out","w",stdout);
    int c, t;
    scanf("%d%d",&c,&t);

    if(c <= 3){
        sub2::solve(t);
        return 0;
    }

    if(4 <= c && c <= 6){
        while(t--)
            sub1::solve();
        return 0;
    }
    return 0;
}
/*
0 1
4 20
1100

001100
*/
