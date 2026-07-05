#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <cstring>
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
const int N = 2e2+10,M = 3e3+10,G = 1e6+10,P = std::sqrt(M);
const int nf = 1e9+10;
static char s[N];
static int c,T,n,k;
struct work1{
    char t[N];
    inline int ct(char *t,int m){
        int ans = 0;bool ok = 0;
        FOR(i,1,m){
            bool flg = 0;
            FOR(j,i,std::min(m,i+n-1)){
                if(s[j-i+1]!=t[j]){
                    flg = 1;
                    if(t[j]<s[j-i+1])ans+=m-j+1;
                    break;
                }
                else ++ans;
            }
            if(i+n-1<=m&&!flg)ok = 1,--ans;
            if(ans>k)break;
        }
        if(!ok)ans = k+1;
        return ans;
    }
    void solve(){
        readx(n),readx(k);
        scanf("%s ",s+1);
        FOR(i,1,n)s[i]^=48;
        // printf("n:%d k:%d\n",n,k);
        // FOR(i,1,n)putchar(s[i]+'0');putchar(10);
        int ans = nf;
        FOR(m,n,15){
            int mxm = (1<<m)-1;
            FOR(S,0,mxm){
                FOR(j,1,m)t[j] = (S>>j-1)&1;
                if(ct(t,m)==k){
                    ans = m;break;
                }
            }
            if(ans!=nf)break;
        }
        if(ans!=nf){
            FOR(i,1,ans)putchar(t[i]+'0');putchar(10);
        }
        else{
            puts("Impossible");
        }
    }
    void main(){
        for(;T--;solve());
    }
}A;
struct work2{
    struct node{
        int x,y;
        bool type;
    }pr[N][M];
    int f[N][M],stk[G],tp;
    inline void renew(int &x,node &pr,int v,int i,int j,bool type){
        if(x>v){
            x = v;
            pr = (node){i,j,type};
        }
    }
    void solve(){
        //rd
        readx(n);readx(k);scanf("%s ",s+1);
        //init and dp
        int pre = n*(n-1)/2+(n-1);
        if(pre>k||n==1)return puts("Impossible"),void();
        // puts("Yes");
        FOR(i,0,n-2)FOR(j,pre,k)f[i][j] = nf;
        f[n-2][pre] = n;
        FOR(j,pre,k-1){
            REP(i,n-2,1)renew(f[0][j],pr[0][j],f[i][j]+1,i,j,1);
            REP(i,std::min(n-2,k-j-1),0){
                int x = std::min(n-2,i+1),y = j+i+1;
                renew(f[x][y],pr[x][y],f[i][j]+1,i,j,0);
            }
        }
        //output ans
        bool flg = 0;
        int ans = nf;
        FOR(i,0,n-2)renew(ans,pr[0][k+1],f[i][k],i,k,0);
        // printf("ans:%d\n",ans);
        if(ans==nf)puts("Impossible");
        else{
            int x = pr[0][k+1].x,y = pr[0][k+1].y;
            tp = 0;
            while(!(x==n-2&&y==pre&&f[x][y]==n)){
                node t = pr[x][y];
                stk[++tp] = t.type;
                x = t.x,y = t.y;
            }
            FOR(i,1,n)putchar('0');
            for(;tp;putchar(stk[tp--]+'0'));
            putchar(10);
        }
    }
    void main(){
        for(;T--;solve());
    }
}B;
// struct work3{
//     int f[51][51][M][P];
//     void solve(){

//     }
//     void main(){

//     }
// }C;
signed main(){
    //file
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    //solve
    readx(c),readx(T);
    if(c<=3)A.main();
    else if(c<=6)B.main();
    else{
        for(;T--;){
            readx(n),readx(k);
            scanf(" %s",s+1);
            FOR(i,1,n)putchar(s[i]);putchar(10);
        }
    }
    return 0;
}