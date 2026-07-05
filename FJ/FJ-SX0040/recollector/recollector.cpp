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
const int N = 5e3+10,mo = 998244353;
static int c,T,n,e[N<<1],ne[N<<1],h[N],tot;
inline void add(int x,int y){
    e[++tot] = y,ne[tot] = h[x],h[x] = tot;
}
struct work1{
    struct node{
        ll a,b;
        void init(){
            a = b = 0;
        }
        node operator+(const node &A)const {
            return (node){(0ll+a+A.a)%mo,(0ll+b+A.b)%mo};
        }
        node& operator+=(const node &A){
            a = (0ll+a+A.a)%mo,b = (0ll+b+A.b)%mo;
            return *this;
        }
        node operator*(const node &A)const {
            return (node){1ll*a*A.a%mo,(1ll*a*A.b+1ll*A.a*b)%mo};
        }
    }f[N][N],g[N][N],tmp[N],tg[2][N];
    int mx[N],pr[N],sf[N],stk[N],tp,sz[N];
    inline void ckmax(int &x,int y){
        x<y&&(x=y);
    }
    inline int ksm(int a,int b){
        int c = 1;for(;b;b>>=1,a = 1ll*a*a%mo)if(b&1)c = 1ll*c*a%mo;
        return c;
    }
    int inv[N];
    inline void init_inv(int n){
        inv[0] = 1;
        FOR(i,1,n)inv[i] = ksm(i,mo-2);
    }
    void dfs(int x,int fr){
        sz[x] = 1;
        GO(x)if(y^fr)dfs(y,x),sz[x]+=sz[y],ckmax(mx[x],mx[y]+1);
        //get stk
        tp = 0;
        GO(x)if(y^fr)stk[++tp] = y;
        if(!tp)return f[x][1] = (node){1,0},mx[x] = 1,void();
        sf[tp+1] = stk[tp+1] = 0;
        // FOR(i,1,tp)printf("%d %d\n",stk[i],mx[stk[i]]);
        // putchar(10);
        //get pr,sf
        FOR(i,1,tp+1)pr[i] = pr[i-1]+mx[stk[i]];
        REP(i,tp,0)sf[i] = sf[i+1]+mx[stk[i]];
        //init g_{0/1},get g_{0/1}
        REP(i,tp+1,0)FOR(j,0,sf[i])g[i][j] = (node){0,0};
        g[tp+1][0] = (node){1,0};
        REP(i,tp,1){
            int y = stk[i];
            FOR(j,0,sf[i+1])FOR(k,1,mx[y])g[i][j+k]+=g[i+1][j]*f[y][k]*(node){1,sz[y]};
        }
        // printf("x:%d\n",x);
        // FOR(i,0,tp+1)FOR(j,0,pr[i])printf("i:%d %d %d\n",i,g[0][i][j].a,g[0][i][j].b);
        // printf("x:%d\n",x);
        // REP(i,tp+1,0)FOR(j,0,sf[i])printf("i:%d %d %d\n",i,g[1][i][j].a,g[1][i][j].b);
        //get tmp and f
        // printf("x:%d\n",x);
        int now = 1,pre = 0;
        tg[now][0] = (node){1,0};
        FOR(i,1,tp){
            std::swap(now,pre);
            int y = stk[i];
            FOR(j,0,pr[i-1])FOR(k,0,sf[i+1])tmp[j+k]+=tg[pre][j]*g[i+1][k];
            // printf("i:%d\n",i);
            // FOR(j,0,pr[i-1]+sf[i+1])printf("j:%d %d %d\n",j,tmp[j].a,tmp[j].b);
            FOR(j,0,pr[i-1]+sf[i+1])FOR(k,1,mx[y])
                f[x][k+1]+=tmp[j]*f[y][k]*(node){1ll*k*inv[k+j]%mo,0};
            FOR(j,0,pr[i-1]+sf[i+1])tmp[j] = (node){0,0};
            if(i!=tp)FOR(j,0,pr[i-1])FOR(k,1,mx[y])tg[now][j+k]+=tg[pre][j]*f[y][k]*(node){1,sz[y]};
            FOR(j,0,pr[i-1])tg[pre][j] = (node){0,0};
        }
        // printf("show:%d\n",x);
        // FOR(j,1,mx[x])printf("%d %d\n",f[x][j].a,f[x][j].b);
    }
    void solve(){
        // node t = {1,2};
        // t = t*(node){2,0};
        // printf("t::%d %d\n",t.a,t.b);
        //rd
        readx(n);
        int tx,ty;FOR(i,2,n)readx(tx),readx(ty),add(tx,ty),add(ty,tx);
        //dfs 
        dfs(1,0);
        //get ans,output
        int ans = 0;FOR(j,1,mx[1])ans = (0ll+ans+f[1][j].b)%mo;
        output(ans),putchar(10);
        //init f,mx,h,tot
        FOR(i,1,n)FOR(j,1,mx[i])f[i][j] = (node){0,0};
        FOR(i,1,n)mx[i] = h[i] = 0;tot = 0;
    }
    void main(){
        init_inv(5e3);
        //T
        for(;T--;solve());
    }
}A;
signed main(){
    //file
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //solve
    readx(c),readx(T);
    A.main();
    return 0;
}