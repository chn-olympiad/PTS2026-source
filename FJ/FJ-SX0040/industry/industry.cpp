#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <queue>
#define FOR(i,a,b) for(int i = (a);i <= (b);++i)
#define REP(i,a,b) for(int i = (a);i >= (b);--i)
#define GO(x) for(int i = h[x],y = e[i];i;y = e[i=ne[i]])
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
const int N = 1e5+10,G = (2e3+10)*(std::__lg(2000+10)+2);
const int be = 131,mo = 1e9+7;
static int e[N<<1],ne[N<<1],h[N],tot,deg[N];
static int c,T,n,m;
inline void add(int x,int y){
    e[++tot] = y,ne[tot] = h[x],h[x] = tot;++deg[x];
}
struct work1{
    int rt,p[2][N],tp[2];
    int cal(int x,int y,int r){
        int rk;
        if(x==rt){
            if(y==x)rk = 1;
            else rk = 2;
        }
        else{
            if(y==x)rk = 1;
            else{
                if(y==rt)rk = 2;
                else rk = 3;
            }
        }
        return rk<=r;
    }
    void get(int x,int y,int *p,int &tp){
        tp = 0;
        if(x==y){
            p[++tp] = x;
        }
        else{
            if(y==rt)std::swap(x,y);
            if(x==rt){
                p[++tp] = x,p[++tp] = y;
            }
            else{
                p[++tp] = x,p[++tp] = y;
                p[++tp] = rt;
            }
        }
    }
    void main(){
        //get rt,
        rt = -1;
        FOR(i,1,n)if(deg[i]==n-1){rt = i;break;}
        if(rt==-1)puts("err"),exit(0);
        //get qy
        int s,t,ox,oy,r;
        FOR(i,1,m){
            readx(s),readx(t),readx(ox),readx(oy),readx(r);
            if(ox)get(s,t,p[0],tp[0]);
            else get(s,s,p[0],tp[0]);
            if(oy)get(s,t,p[1],tp[1]);
            else get(t,t,p[1],tp[1]);
            int ans = 0;
            FOR(i,1,tp[0])FOR(j,1,tp[1])ans+=cal(p[0][i],p[1][j],r);
            output(ans),putchar(10);
        }
    }
}A;
struct work2{
    int sn[N],sz[N],fa[N],dep[N],top[N],dfn[N],dfsct;
    // struct D0{
    //     #define ls (x<<1)
    //     #define rs (x<<1|1)
    //     #define mid ((l+r)>>1)
    //     int tr[N<<2],ad[N<<2];
    //     inline void pushup(int x){
    //         tr[x] = tr[ls]+tr[rs];
    //     }
    //     inline void add_ad(int x,int l,int r,int d){
    //         ad[x]+=d;tr[x]+=(r-l+1)*d;
    //     }
    //     inline void pushdown(int x,int l,int r){
    //         if(ad[x])add_ad(ls,l,mid,ad[x]),add_ad(rs,mid+1,r,ad[x]),ad[x] = 0;
    //     }
    //     void my_ad(int x,int l,int r,int pl,int pr,int d){
    //         if(r<pl||l>pr)return;
    //         if(pl<=l&&r<=pr)return add_ad(x,l,r,d),void();
    //         pushdown(x,l,r);
    //         my_ad(ls,l,mid,pl,pr,d),my_ad(rs,mid+1,r,pl,pr,d);
    //         pushup(x);
    //     }
    //     int qy(int x,int l,int r,int pl,int pr){
    //         if(r<pl||l>pr)return 0;
    //         if(l==r)return tr[x];
    //         pushdown(x,l,r);
    //         return qy(ls,l,mid,pl,pr)+qy(rs,mid+1,r,pl,pr);
    //     }
    //     #undef ls
    //     #undef rs
    //     #undef mid
    // }t0;
    struct D1{
        int tr[N];
        void my(int x,int d){
            for(;x<=n;tr[x]+=d,x+=x&-x);
        }
        void my(int l,int r,int d){
            my(l,d),my(r+1,-d);
        }
        int qy(int x){
            int ans = 0;for(;x;ans+=tr[x],x&=x-1);return ans;
        }
    }t0;
    void dfs0(int x,int fr){
        sz[x] = 1;
        dep[x] = dep[fr]+1;
        fa[x] = fr;
        GO(x)if(y^fr){
            dfs0(y,x);sz[x]+=sz[y];
            if(sz[sn[x]]<sz[y])sn[x] = y;
        }
        GO(x)if(y^fr&&y^sn[x]){
            if(sz[x]<sz[y]*2)puts("Err"),exit(0);
        }
    }
    void dfs1(int x,int tt,int pre){
        if(!x)return;
        // if(pre>std::__lg(n))printf("x:%d err\n",x),exit(0);
        top[x] = tt;
        dfn[x] = ++dfsct;
        dfs1(sn[x],tt,pre);
        GO(x)if(y^fa[x]&&y^sn[x])dfs1(y,y,pre+1);
    }
    int ct = 0;
    void cg(int x,int y,int d,int &ans){
        // return;
        // printf("x:%d y:%d d:%d\n",x,y,d);
        ans = 0;
        for(;top[x]!=top[y];x = fa[top[x]]){
            ++ct;
            if(dep[top[x]]<dep[top[y]])std::swap(x,y);
            t0.my(dfn[top[x]],dfn[x],d);
            ans+=dfn[x]-dfn[top[x]]+1;
        }
        if(dep[x]<dep[y])std::swap(x,y);
        t0.my(dfn[y],dfn[x],d);
        ans+=dfn[x]-dfn[y]+1;
        // printf("end\n");
    }
    void main(){
        //dfs0,dfs1
        dfs0(1,0),dfs1(1,1,0);
        // t0.my(1,1);
        // printf("%d %d %d\n",t0.qy(1),t0.qy(2),t0.qy(n));
        // FOR(i,1,n)printf("%d ",sn[i]);putchar(10);
        // FOR(i,1,n)if(top[i]==1)printf("%d ",i);putchar(10);
        // return;
        // return;
        //get qy
        // return;
        // FOR(i,1,n)cg(1,n,1);
        // return;
        int s,t,ox,oy,r,tmp;
        FOR(i,1,m){
            readx(s),readx(t),readx(ox),readx(oy),readx(r);
            // if(i==100)exit(0);
            int ans = 0;
            if(ox&&oy){
                cg(s,t,1,tmp);
                // printf("s:%d t:%d %d\n",s,t,t0.qy(n));
                output(tmp);
                cg(s,t,-1,tmp);
            }
            else if(!ox&&!oy){
                output(s==t);
            }
            else{
                if(oy)std::swap(s,t);
                cg(s,t,1,tmp);
                output(t0.qy(dfn[t]));
                cg(s,t,-1,tmp);
            }
            putchar(10);
        }
        // printf("ct:%d\n",ct);
    }
}B;
static int pw[N];
inline void init_pw(int n){
    pw[0] = 1;
    FOR(i,1,n)pw[i] = pw[i-1]*be%mo;
}
#define mid ((l+r)>>1)
static int hs[G],ls[G],rs[G],sgct;
inline void pushup(int x,int l,int r){
    hs[x] = (1ll*hs[ls[x]]*pw[mid-l+1]+hs[rs[x]])%mo;
}
void merge(int &x,int p,int l,int r){
    if(!p)return;
    if(!x)return x=p,void();
    if(l==r)return hs[x]+=hs[p],void();
    merge(ls[x],ls[p],l,mid),merge(rs[x],rs[p],mid+1,r);
    pushup(x,l,r);
}
void my_pos(int &x,int l,int r,int pos,int d){
    // if(l==1&&r==n)printf("l:%d r:%d pos:%d\n",l,r,pos);
    if(r<pos||l>pos)return;
    if(!x)x = ++sgct;
    if(l==r)return hs[x]+=d,void();
    my_pos(ls[x],l,mid,pos,d),my_pos(rs[x],mid+1,r,pos,d);
    pushup(x,l,r);
}
bool qy(int x,int p,int l,int r){//>
    if(l==r)return hs[x]>hs[p];
    if(hs[rs[x]]==hs[rs[p]])return qy(ls[x],ls[p],l,mid);
    return qy(rs[x],rs[p],mid+1,r);
}
void init(){
    FOR(i,1,sgct)ls[i] = rs[i] = hs[i] = 0;
    sgct = 0;
}
#undef mid
struct work3{
    int rt[N],rk[N];
    int fa[N];
    void dfs(int x,int fr){
        fa[x] = fr;
        GO(x)if(y^fr)dfs(y,x);
    }
    int f[2010][2010],pre[N];
    struct node{
        int x,p;
        bool operator<(const node& A)const {
            return qy(p,A.p,1,n);
        }
    };
    int ct[N];
    inline void cal(int *f,int rtp){
        // printf("rt:%d\n",rtp);
        //init rt,deg,t0
        FOR(i,1,n)deg[i] = pre[i],rt[i] = 0;
        init();
        //dfs
        dfs(rtp,0);
        // FOR(i,1,n)printf("%d %d\n",fa[i],deg[i]);
        //queue get rk
        std::priority_queue<node> q;
        FOR(i,1,n)if(deg[i]==1&&i!=rtp)q.push((node){i,rt[i]});
        //get f
        int pre = 0,now = 1;
        while(!q.empty()){
            node t = q.top();q.pop();
            int x = t.x;
            if(qy(rt[x],pre,1,n))rk[x] = ++now;
            else rk[x] = now;
            pre = rt[x];
            if(x==rtp)break;
            // printf("x:%d rk:%d\n",x,rk[x]);
            int f = fa[x];
            my_pos(rt[f],1,n,rk[x],1);
            merge(rt[f],rt[x],1,n);
            --deg[f];
            
            bool flg = (f==rtp&&!deg[f])||(f!=rtp&&deg[f]==1);
            // printf("f:%d deg:%d flg:%d\n",f,deg[f],flg);
            if(flg)q.push((node){f,rt[f]});
        }
        FOR(i,1,n)++ct[rk[i]];
        REP(i,rk[rtp],0)ct[i]+=ct[i+1];
        FOR(i,1,n)f[i] = ct[rk[i]+1]+1;
        FOR(i,0,n)ct[i] = 0;
    }
    int dep[N],p[2][N],tp[2];
    void dfs0(int x,int fr){
        dep[x] = dep[fr]+1;
        fa[x] = fr;
        GO(x)if(y^fr)dfs0(y,x);
    }
    void get(int x,int y,int *p,int &tp){
        tp = 0;
        if(dep[x]<dep[y])std::swap(x,y);
        for(;dep[x]!=dep[y];)p[++tp] = x,x = fa[x];
        while(x!=y)p[++tp] = x,p[++tp] = y,x = fa[x],y = fa[y];
        p[++tp] = x;
    }
    void main(){
        FOR(i,1,n)pre[i] = deg[i];
        init_pw(n);
        //cal all f
        FOR(i,1,n)cal(f[i],i);
        // FOR(i,1,n){
        //     printf("i:%d\n",i);
        //     FOR(j,1,n){
        //         printf("%d ",f[i][j]);
        //     }
        //     putchar(10);
        // }
        //get qy
        dfs0(1,0);
        int s,t,ox,oy,r,tmp;
        FOR(i,1,m){
            readx(s),readx(t),readx(ox),readx(oy),readx(r);
            // if(i==100)exit(0);
            int ans = 0;
            if(ox)get(s,t,p[0],tp[0]);
            else get(s,s,p[0],tp[0]);
            if(oy)get(s,t,p[1],tp[1]);
            else get(t,t,p[1],tp[1]);
            FOR(i,1,tp[0])FOR(j,1,tp[1])ans+=f[p[0][i]][p[1][j]]<=r;
            output(ans),putchar(10);
        }
    }
}C;
signed main(){
    //file
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    //rd
    readx(c),readx(n);
    int tx,ty;FOR(i,2,n)readx(tx),readx(ty),add(tx,ty),add(ty,tx);
    readx(m);
    //solve
    if(c==1)A.main();
    else if(c==2)B.main();
    else C.main();
    return 0;
}