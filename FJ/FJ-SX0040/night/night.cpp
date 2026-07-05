#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#define FOR(i,a,b) for(int i = (a);i <= (b);++i)
#define REP(i,a,b) for(int i = (a);i >= (b);--i)
#define GO(x) for(int i = h[x],y = e[i];i;y = e[i=ne[i]])
#define ll long long
static char stkk[200];
template<typename T>inline void output(T x){
    if(!x)return putchar('0'),void();
    if(x<0)x = ~x+1,putchar('-');
    int top = 0;
    for(;x;stkk[++top]=x%10^48,x/=10);
    for(;top;putchar(stkk[top--]));
}
template<typename T>inline void readx(T &x){
    x = 0;int y = 1;char c = getchar();
    for(;c<48||c>58;c = getchar())if(c=='-')y = -1;
    for(;c>=48&&c<=58;c = getchar())x = (x<<1)+(x<<3)+(c^48);
    x *= y;
}
const int N = 260+10;
static int c,T,n,m;
static int a[N],b[N];
const int dx[] = {1,2,1,2,1,1};
struct work1{
    int d[N],l,r;
    void op1(){
        d[++r] = d[l]^d[l+1];l+=2;
    }
    void op2(){
        d[--l] = d[r]^d[r-1];r-=2;
    }
    int stk[N],tp;
    void solve(){
        //rd   
        readx(n),readx(m);
        FOR(i,1,n)readx(a[i]);
        FOR(i,1,m)readx(b[i]);
        // printf("n:%d m:%d n-m:%d\n",n,m,n-m);
        //forall S,check
        int mxm = (1<<n-m)-1;
        FOR(S,0,mxm){
            int T = S;
            tp = 0;
            l = n,r = n-1;
            FOR(i,1,n)d[++r] = a[i];
            // FOR(i,l,r)printf("%d ",d[i]);putchar(10);
            FOR(j,1,n-m){
                if((stk[j]=(T&1)))op2();
                else op1();
                T>>=1;
            }
            // bool tmp = 1;
            // FOR(i,1,n-m)printf("%d ",stk[i]);putchar(10);
            // FOR(i,1,n-m)tmp&=stk[i]==dx[i]-1;
            // if(tmp){
                // FOR(i,l,r)printf("%d ",d[i]);putchar(10);
            // }
            bool flg = 1;FOR(i,l,r)flg&=d[i]==b[i-l+1];
            if(flg){
                puts("Yes");
                FOR(i,1,n-m)output(stk[i]+1),putchar(' ');
                putchar(10);
                return;
            }
        }
        puts("No");
    }
    void main(){
        //T
        // printf("T:%d\n",T);
        FOR(i,1,T){
            // if(i==60){
            //     readx(n),readx(m);
            //     FOR(i,1,n)readx(a[i]);
            //     FOR(j,1,m)readx(b[i]);
            //     printf("%d %d\n",n,m);
            //     FOR(i,1,n)printf("%d ",a[i]);putchar(10);
            //     // FOR(i,1,m)printf("%d ",b[i]);putchar(10);
            //     // exit(0);
            // }
            solve();
        }
    }
}A;
struct work2{
    void solve(){
        readx(n),readx(m);
        int s = 0;
        FOR(i,1,n)readx(a[i]),s^=a[i];
        FOR(i,1,m)readx(b[i]);
        if(s==b[1]){
            puts("Yes");
            FOR(i,1,n-m)putchar('1'),putchar(' ');
            putchar(10);
        }
        else puts("No");
    }
    void main(){
        for(;T--;solve());
    }
}B;
signed main(){
    //file
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    //solve
    readx(c),readx(T);
    if(c<=2)A.main();
    else if(c==3)B.main();
    return 0;
}