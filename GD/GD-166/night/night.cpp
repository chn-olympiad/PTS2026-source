#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define FRR(file) freopen(file,"r",stdin)
#define FRW(file) freopen(file,"w",stdout)
#define TIMESTAMP cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC<<"s"<<endl;
#define _rep(i,a,b) for (int i=(a);i<=(b);++i)
#define _rrep(i,a,b) for (int i=(a);i>=(b);--i)
#define _reps(i,a,b,c) for (int i=(a);i<=(b);c)
#define _rreps(i,a,b,c) for (int i=(a);i>=(b);c)
#define _graph(i,u) for (int i=h[u];~i;i=ne[i])
#define _iter(it,a) for (auto it=(a).begin();it!=(a).end();++it)
#define i32 signed
#define i64 long long
#define u32 unsigned
#define u64 unsigned long long

typedef pair<int,int> pii;

const int N=255;

int c,T,n,m;
int a[N],b[N];

int main() {
    FRR("night.in");
    FRW("night.out");
    // FRR("night4.in");
    // FRW("my.out");
    scanf("%d %d",&c,&T);
    while (T--) {
        scanf("%d %d",&n,&m);
        _rep(i,1,n) scanf("%d",&a[i]);
        _rep(i,1,m) scanf("%d",&b[i]);
        if (n<m) puts("No");
        else if (n==m) {
            bool same=true;
            _rep(i,1,n) if (a[i]!=b[i]) {
                same=false;
                break;
            }
            if (same) puts("Yes"),puts("");
            else puts("No");
        } else if (c<=2) {
            bool ok=false;
            _rep(t,0,(1<<(n-m))-1) {
                deque<int> vec;
                _rep(i,1,n) vec.emplace_back(a[i]);
                _rep(i,0,n-m-1) {
                    if ((t>>i)&1) {
                        int a=vec.back(); vec.pop_back();
                        int b=vec.back(); vec.pop_back();
                        vec.emplace_front(a^b);
                    } else {
                        int a=vec.front(); vec.pop_front();
                        int b=vec.front(); vec.pop_front();
                        vec.emplace_back(a^b);
                    }
                }
                bool same=true;
                _rep(i,1,m) {
                    if (vec.front()==b[i]) vec.pop_front();
                    else {
                        same=false;
                        break;
                    }
                }
                if (!same) continue;
                else {
                    puts("Yes");
                    _rep(i,0,n-m-1) {
                        if ((t>>i)&1) printf("2 ");
                        else printf("1 ");
                    }
                    putchar(10);
                    ok=true;
                    break;
                }
            }
            if (!ok) puts("No");
        } else if (c==3) {
            int sum=0;
            _rep(i,1,n) sum^=a[i];
            if (sum!=b[1]) puts("No");
            else {
                puts("Yes");
                _rep(i,1,n-1) printf("1 ");
                putchar(10);
            }
        } else {
            puts("Yes");
            _rep(i,1,n-m) printf("1 ");
            putchar(10);
        }
    }
    return 0;
}

/*
7 1
50 5
1 1 1 153679050 389491256 614762126 330646372 1069961504 145615012 284563638 537707342 38514896 107974554 934701792 450187312 188086376 299817464 1068186386 566779234 1026026190 480258186 802551444 937773636 213834788 449377204 330834010 27558012 614488584 996557804 870689654 234553156 363551418 591437136 401676814 461486792 889464658 399797568 726015708 358002328 1061981638 433799254 379250486 959962772 712979366 112572864 422918006 660589512 728724470 372607314 205507758
1 1 1 55589662 278959470
*/