#include<bits/stdc++.h>
#define For(i,s,t) for(int i=(s);i<=(t);++i)
#define Down(i,s,t) for(int i=(s);i>=(t);--i)
#define inf 0x3f3f3f3f
#define Inf (1ll<<60)
#define ls (i<<1)
#define rs (i<<1|1)
#define lowbit(x) ((x)&(-(x)))
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
char buf[1<<20],*p1,*p2;
#define gc() (p1==p2 ? (p2=buf+fread(p1=buf,1,1<<20,stdin),p1==p2 ? EOF : *p1++) : *p1++)
#define read() ({\
    int x=0,f=1;\
    char c=gc();\
    while(c<'0' || '9'<c) f=(c=='-' ? -1 : 1),c=gc();\
    while('0'<=c && c<='9') x=(x<<1)+(x<<3)+(c&15),c=gc();\
    x*f;\
})
inline int max(int x,int y){return x>y ? x : y;}
inline int min(int x,int y){return x<y ? x : y;}
inline ll max(ll x,ll y){return x>y ? x : y;}
inline ll min(ll x,ll y){return x<y ? x : y;}
const int N=1e5+500;
int n,m,tid,d[N];
struct Edge{int from,to;}e[N<<1];
int num,h[N];
void add(int f,int t){e[++num]=Edge{h[f],t},h[f]=num;}
int sub1_f(int rt,int x,int y){
    if(rt==x) return (x==y ? 1 : 2);
    if(x==y) return 1;
    return (rt==y ? 2 : 3);
}
vector<int> arr1,arr2;
void Subtask1(){
    For(u,1,n)
        for(int i=h[u];i;i=e[i].from)
            ++d[e[i].to];
    int rt=0;
    For(i,1,n)
        if(d[i]==n-1)
            rt=i;
    cerr<<rt;
    m=read();
    int u,v,t1,t2,r;
    while(m--){
        u=read(),v=read(),t1=read(),t2=read(),r=read();
        arr1.clear(),arr2.clear();
        if(t1){
            arr1.push_back(u);
            if(u!=v) arr1.push_back(v);
            if(u!=v && u!=rt && v!=rt) arr1.push_back(rt);
        }
        else
            arr1.push_back(u);
        if(t2){
            arr2.push_back(u);
            if(u!=v)arr2.push_back(v);
            if(u!=v && u!=rt && v!=rt) arr2.push_back(rt);
        }
        else
            arr2.push_back(v);
        int res=0;
        for(int x : arr1)
            for(int y : arr2)
                res+=(sub1_f(rt,x,y)<=r);
        printf("%d\n",res);
    }
    exit(0);
}
int dep[N];
struct Data_LCA{
    int f[N][18];
    void init(int u,int fa){
        f[u][0]=fa;
        For(i,1,17) f[u][i]=f[f[u][i-1]][i-1];
    }
    int get(int x,int y){
        if(dep[x]<dep[y]) swap(x,y);
        int delta=dep[x]-dep[y];
        For(i,0,17)
            if((delta>>i)&1)
                x=f[x][i];
        if(x==y) return x;
        Down(i,17,0)
            if(f[x][i]!=f[y][i])
                x=f[x][i],y=f[y][i];
        return f[x][0];
    }
}LCA;
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    LCA.init(u,fa);
    for(int i=h[u];i;i=e[i].from){
        int v=e[i].to;
        if(v==fa) continue;
        dfs(v,u);
    }
}
void Subtask2(){
    dfs(1,0);
    int s,t,t1,t2,r;
    m=read();
    while(m--){
        s=read(),t=read(),t1=read(),t2=read(),r=read();
        int x=LCA.get(s,t),dist=dep[s]+dep[t]-(dep[x]<<1)+1;
        if(t1 && t2) 
            printf("%d\n",dist);
        else if(t1 || t2 || s==t)
            printf("1\n");
        else
            printf("0\n"); 
    }
    exit(0);
}
void Subtask3(){
    exit(0);
}
const int K=131;
ull pw[N];
struct Node{
    int len;
    vector<int> val;
    vector<ull> h;
    void init(){
        len=val.size();
        sort(val.begin(),val.end(),greater<int>());
        ull lst=0;
        for(int i=0;i<len;++i){
            lst=lst*K+val[i];
            h.emplace_back(lst);
        }
    }
    ull get(int l,int r){return h[r]-h[l-1]*pw[r-l+1];}
    bool operator >(const Node x) const{
        if(len==0) return 0;
        if(x.len==0) return 1;
        int L=0,R=min(len,x.len)-1,mid,ans=-1;
        while(L<=R){
            mid=L+R>>1;
            if(h[L]==h[R])
                L=mid+1;
            else
                ans=mid,R=mid-1;
        }
        return ans==-1 ? len>x.len : val[ans]>x.val[ans];
    }
    bool operator ==(const Node x) const{
        return (len!=x.len ? 0 : (!len || h[len-1]==x.h[len-1]));
    }
}a[N];
vector<int> p[N];
int high[N],f[N];
void dfs1(int u,int fa){
    high[u]=1;
    f[u]=fa;
    for(int i=h[u];i;i=e[i].from){
        int v=e[i].to;
        if(v==fa) continue;
        dfs1(v,u);
        high[u]=max(high[u],high[v]+1);
    }
    p[high[u]].push_back(u);
}
struct Act{int u,r,id;};
vector<Act> qy[N];
int rk[N],Ans[N],hct[N],hrk[N];
void Subtask4(){
    m=read();
    int s,t,r;
    For(i,1,m)
        s=read(),t=read(),read(),read(),r=read(),qy[s].push_back(Act{t,r,i});
    pw[0]=1;
    For(i,1,n) pw[i]=pw[i-1]*K;
    For(rt,1,n){
        For(i,1,n) p[i].clear(),p[i].shrink_to_fit(),hct[i]=0;

        dfs1(rt,0);
        for(int u : p[1])
            a[f[u]].val.emplace_back(1),++hct[1],hrk[u]=0;
        
        For(i,2,high[rt]-1){
            int ct=0;
            for(int u : p[i])
                a[u].init(),rk[++ct]=u;
            if(!ct) break;
            hct[i]=ct;
            sort(rk+1,rk+ct+1,[](int x,int y){return a[x]>a[y];});
            int v=ct,lst=1;
            For(j,2,ct)
                if(!(a[rk[j]]==a[rk[lst]]))
                    while(lst<j){
                        hrk[rk[lst]]=ct-j+1;
                        ++lst;
                    }
            while(lst<ct){
                hrk[rk[lst]]=0;
                ++lst;
            }
            for(int u : p[i])
                a[f[u]].val.emplace_back(hrk[u]);
        }
        For(i,2,n) hct[i]+=hct[i-1];
        for(Act x : qy[rt])
            Ans[x.id]=(hct[high[x.u]-1]+hrk[x.u]+1<=x.r);
    }
    For(i,1,m) printf("%d\n",Ans[i]);
    exit(0);
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    tid=read(),n=read();
    int u,v;
    For(i,2,n) u=read(),v=read(),add(u,v),add(v,u);
    if(tid==1) Subtask1();
    if(tid==2) Subtask2();
    if(3<=tid && tid<=4) Subtask3();
    if(5<=tid && tid<=8) Subtask4();
    return 0;   
}