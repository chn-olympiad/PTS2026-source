#include <bits/stdc++.h>
using namespace std;
bool __st__;
#define endl '\n'
#define u32 unsigned
const int N=5010;
const u32 mod=998244353;
template<typename tp> inline void cmin(tp &a,tp b){(b<a)&&(a=b);}
template<typename tp> inline void cmax(tp &a,tp b){(b>a)&&(a=b);}
template<typename tp> inline tp pmin(tp a,tp b){return a<b?a:b;}
template<typename tp> inline tp pmax(tp a,tp b){return a>b?a:b;}
inline void addmod(u32 &a,u32 b){(a+=b);(a>=mod)&&(a-=mod);}
inline void submod(u32 &a,u32 b){addmod(a,mod-b);}
inline u32 plsmod(u32 a,u32 b){addmod(a,b);return a;}
inline u32 minmod(u32 a,u32 b){return plsmod(a,mod-b);}
inline u32 mulmod(u32 a,u32 b){return 1ull*a*b%mod;}
int __id__,n;
struct edge{int v,nxt;}es[N*2];
int head[N],gcnt;
inline void add_edge(int u,int v){es[++gcnt]={v,head[u]};head[u]=gcnt;}
int mxh[N],mnh[N];
int siz[N];
u32 inv[N];
u32 ans;
u32 fpow(u32 x,u32 p){
    u32 res=1;
    while(p){
        if(p&1) res=mulmod(res,x);
        x=mulmod(x,x);
        p>>=1;
    }
    return res;
}
u32 getinv(u32 x){return fpow(x,mod-2);}
void dfs1(int u,int fa){
    mxh[u]=1;
    siz[u]=1;
    mnh[u]=1000000000;
    for(int i=head[u];i;i=es[i].nxt){
        int v=es[i].v;
        if(v==fa) continue;
        dfs1(v,u);
        siz[u]+=siz[v];
        cmin(mnh[u],mnh[v]+1);
        cmax(mxh[u],mxh[v]+1);
    }
    if(mnh[u]>n) mnh[u]=1;
}
u32 tmp[N];
struct poly{
    int mn;//min
    vector<u32> x;//[x^{i-mn}] f(x)
    poly operator*(const poly o)const{
        poly r;
        r.mn=mn+o.mn;
        r.x.resize(x.size()+o.x.size(),0);
        for(int i=0;i<(int)x.size();i++){
            for(int j=0;j<(int)o.x.size();j++){
                addmod(r.x[i+j],mulmod(x[i],o.x[j]));
            }
        }
        r.shrink_to_fit();
        return r;
    }
    poly operator/(poly o)const{
        poly r;
        memset(tmp,0,sizeof(tmp[0])*(o.x.size()+2));
        assert(o.x[0]!=0);
        r.x.resize(x.size(),0);
        u32 iv=getinv(o.x[0]);
        tmp[0]=iv;
        for(int i=1;i<(int)o.x.size();i++){
            for(int j=0;j<i;j++){
                submod(tmp[i],mulmod(tmp[j],o.x[i-j]));
            }
            tmp[i]=mulmod(tmp[i],iv);
        }
        for(int i=0;i<(int)x.size();i++){
            for(int j=0;j<(int)o.x.size();j++){
                if(i+j>(int)x.size()) break;
                addmod(r.x[i+j],mulmod(tmp[j],x[i]));
            }
        }
        r.shrink_to_fit();
        r.mn=(mn-o.mn);
        return r;
    }
    u32 operator[](const int i)const{
        assert(i>=mn);
        return x[i-mn];
    }
    void change(int i,u32 q){
        addmod(x[i-mn],q);
    }
    int mnk()const{
        return mn;
    }
    int mxk()const{
        return mn+(int)x.size()-1;
    }
    void print()const{
        for(int i=this->mnk();i<=this->mxk();i++){
            cerr<<"{"<<i<<","<<this->operator[](i)<<"}";
        }
        cerr<<endl;
    }
    void shrink_to_fit(){
        while(!x.empty()&&x.back()==0){
            x.pop_back();
        }
    }
};
poly f[N];
void dfs2(int u,int fa){
    for(int _=head[u];_;_=es[_].nxt){
        int v=es[_].v;
        if(v==fa) continue;
        dfs2(v,u);
    }
    if(mxh[u]==1){//leaves
        f[u].mn=1;
        f[u].x.push_back(1);
        return;
    }
    f[u].mn=mnh[u];
    f[u].x.resize(mxh[u]-mnh[u]+1,0);
    poly all;
    all.mn=0;
    all.x.push_back(1);
    for(int _=head[u];_;_=es[_].nxt){
        int v=es[_].v;
        if(v==fa) continue;
        all=all*f[v];
    }
    for(int _=head[u];_;_=es[_].nxt){
        int v=es[_].v;
        if(v==fa) continue;
        all=all/f[v];
        all.shrink_to_fit();
        for(int l=f[v].mnk();l<=f[v].mxk();l++){
            for(int o=all.mnk();o<=all.mxk();o++){
                u32 p=mulmod(mulmod(f[v][l],all[o]),mulmod(l,inv[o+l]));
                f[u].change(l+1,p);
                addmod(ans,mulmod(p,siz[u]-siz[v]-1));
            }
        }
        all=all*f[v];
    }
}
void solve(){
    cin.tie(0)->sync_with_stdio(0);
    memset(head,0,sizeof head);
    gcnt=0;
    ans=0;
    memset(f,0,sizeof f);
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        add_edge(v,u);
        add_edge(u,v);
    }
    dfs1(1,0);
    dfs2(1,0);
    printf("%u\n",ans);
}
bool __ed__;
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    for(int i=2;i<N;i++){
        inv[i]=minmod(0,mulmod(inv[mod%i],mod/i));
    }
    cerr<<abs(&__st__-&__ed__)/1024.0/1024.0<<endl;
    cin.tie(0)->sync_with_stdio(0);
    int _T;
    cin>>__id__>>_T;
    while(_T--) solve();
    cerr<<clock()/(double)CLOCKS_PER_SEC<<endl;
    return 0;
}