#include"perm.h"
#include<bits/stdc++.h>
#define N 30005
#define M 1200005
using namespace std;
int cas,n;

namespace grader2 {
    int n, m;
    std::vector<int> p;
    int ask(std::vector<int> w) {
        std::vector<int> s(n);
        for (int x: w) s[x] = 1;
        for (int i = 0; i < n; i++)
            if (!s[i])
                return i;
        return n;
    }
    int query(int l, int r) {
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid operation."  << "Querying " << l << " " << r << std::endl;
            exit(0);
        }
        m++;
        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
    }
}

namespace bf{
void init(){
    // init disappeared
}
int b[11][11],a[11];
int c[11][11];
int Mex(int l,int r){
    static int vis[11];
    memset(vis,0,sizeof(vis));
    for(int i=l;i<=r;i++) vis[a[i]]=1;
    for(int i=0;i<=n;i++) if(!vis[i]) return i;
    return n;
}
bool check(){
    for(int i=0;i<n;i++) for(int j=i;j<n;j++){
        c[i][j]=Mex(i,j);
        if(c[i][j]!=b[i][j]) return 0;
    }
    return 1;
}
void solve(vector<int> &ans){
    for(int i=0;i<n;i++) for(int j=i;j<n;j++) b[i][j]=query(i,j);
    for(int i=0;i<n;i++) a[i]=i;
    do{
        if(check()){
            for(int i=0;i<n;i++) ans.emplace_back(a[i]);
            return;
        }
    }while(next_permutation(a,a+n));
}
}

/*
namespace flow{
struct Edge{
    int to,nxt,flow,cap;
}ge[M];
int head[N],cnt,cur[N];
void addedge(int u,int v,int fl,int cp){
    ge[cnt].to=v;
    ge[cnt].nxt=head[u];
    ge[cnt].flow=fl;
    ge[cnt].cap=cp;
    head[u]=cnt++;
}
// flow disappeared
}
*/

namespace f2{
    int mat[N<<1];
    bool vis[N<<1];
    vector<int> gv[N<<1];
    bool ad[205][205];
    void clear(){
        for(int i=0;i<=n*2;i++) mat[i]=vis[i]=0,gv[i].clear();
        memset(ad,0,sizeof(ad));
    }
    int dfs(int now){
        vis[now]=1;
        for(auto nx:gv[now]){
            if(!mat[nx]){
                mat[now]=nx;
                mat[nx]=now;
                return 1;
            }
            if(!vis[mat[nx]] and dfs(mat[nx])){
                mat[now]=nx;
                mat[nx]=now;
                return 1;
            }
        }
        return 0;
    }
    void add(int u,int v){
        if(ad[u][v]) return;
        ad[u][v]=ad[v][u]=1;
        gv[u].push_back(v);
        gv[v].push_back(u);
        // cout<<"f2 add "<<u<<' '<<v-n<<endl;
    }
    void solve(){
        for(int i=0;i<n;i++){
            for(int j=0;j<=n*2;j++) vis[j]=0;
            dfs(i);
        }
    }
}

namespace alive{
int qans[N];
map<pair<int,int>,int> mp;
int Mquery(int l,int r){
    if(l==0){
        if(~qans[r]) return qans[r];
        return qans[r]=query(l,r);
    }
    else if(mp.count({l,r})){
        return mp[{l,r}];
    }
    return mp[{l,r}]=query(l,r);
}
#define query Mquery
void init(){
}
int L[N],R[N],a[N],up[N];
bool locked[N],ban[N];
void find0(int &ll,int &rr){
    int l=0,r=n-1,ans=0;
    while(l<=r){
        int mid=(l+r)>>1;
        if(query(0,mid)>0) r=mid-1,ans=mid;
        else l=mid+1;
    }
    // cout<<"0 at "<<ans<<endl;
    ll=rr=ans;
}
void genside(int &cl,int &cr,int l,int r,int cur,int side,int pos,int val){
    int len=val-cur+1;
    if(side==0){
        cl=pos+1;
        cr=pos+len-1;
    }
    else{
        cl=pos-len+1;
        cr=pos-1;
    }
}
void genside2(int &cl,int &cr,int l,int r,int cur,int side,int pos,int val){
    int len=val-cur+1;
    if(side==0){
        cl=pos;
        cr=l-1;
    }
    else{
        cl=r+1;
        cr=pos;
    }
}
void genlr(int &l,int &r,int side,int pos){
    if(side==0){
        l=pos;
    }
    else{
        r=pos;
    }
}
int findside(int L,int R,int cur,int side,int &pos){
    int val=n-1;
    if(side==0){
        int l=0,r=L-1;
        while(l<=r){
            int mid=(l+r)>>1,v=query(mid,R);
            if(v>cur) l=mid+1,pos=mid,val=v;
            else r=mid-1;
        }
    }
    else{
        int l=R+1,r=n-1;
        while(l<=r){
            int mid=(l+r)>>1,v=query(L,mid);
            if(v>cur) r=mid-1,pos=mid,val=v;
            else l=mid+1;
        }
    }
    return val-1;
}
void fatch(vector<int> &ans,int p0){
    static bool vis[N];
    for(int i=0;i<n;i++) vis[i]=0;
    for(auto nx:ans) vis[nx]=1;
    vector<int> rst;
    for(int i=0;i<n;i++) if(!vis[i]) rst.push_back(i);
    for(int i=0;i<n;i++) if(i!=p0 and !ans[i]){
        ans[i]=rst.back();
        rst.pop_back();
    }
}
void solve(vector<int> &ans){
    mp.clear();
    for(int i=0;i<=n;i++) L[i]=R[i]=a[i]=locked[i]=ban[i]=0,up[i]=1e9,qans[i]=-1;
    int l=0,r=0;
    find0(l,r);
    L[0]=R[0]=r;
    locked[0]=1;
    ban[r]=1;
    for(int i=1;i<n;){
        int side=0;
        if(l==0) side=1;
        else if(query(0,r)<=i) side=1;
        // cout<<"finding "<<i<<" side = "<<side<<endl;
        int pos=0;
        int nxt=findside(l,r,i,side,pos);
        if(nxt==i){
            L[nxt]=R[nxt]=pos;
            locked[nxt]=1;
            ban[pos]=1;
        }
        else if(nxt!=n-1){
            int p1=0,p2=0;
            // cout<<pos<<endl;
            genside2(p1,p2,l,r,i,side,pos,nxt);
            L[i]=R[i]=pos;
            locked[i]=1;
            ban[pos]=1;
            for(int j=i+1;j<=nxt;j++) genside(L[j],R[j],l,r,i,side,pos,nxt);
            // cout<<"prev "<<p1<<' '<<p2<<' '<<nxt+1<<endl;
            for(int j=p1;j<=p2;j++) up[j]=min(up[j],nxt+1);
        }
        else{
            for(int j=i;j<=nxt;j++) L[j]=0,R[j]=n-1;
        }
        genlr(l,r,side,pos);
        // cout<<"found "<<nxt;
        i=nxt+1;
        // cout<<" at "<<pos<<" ";
        // cout<<"cur "<<l<<' '<<r<<endl;
    }
    // for(int i=0;i<n;i++) cout<<i<<"at "<<L[i]<<' '<<R[i]<<endl;
    // cout<<"banned ";for(int i=0;i<n;i++) if(locked[i]) cout<<i<<' ';cout<<endl;
    f2::clear();
    for(int i=0;i<n;i++) if(!locked[i]){
        for(int j=L[i];j<=R[i];j++) if(up[j]!=i and !ban[j]) f2::add(i,j+n);
    }
    f2::solve();
    ans.resize(n);
    for(int i=0;i<n;i++) ans[i]=0;
    // for(int i=0;i<n;i++) cout<<f2::mat[i]<<' ';cout<<endl;
    for(int i=0;i<n;i++){
        if(locked[i]) ans[L[i]]=i;
        else if(f2::mat[i]-n<0) continue;
        else ans[f2::mat[i]-n]=i;
    }
    fatch(ans,L[0]);
    // for(int i=0;i<n;i++) cout<<ans[i]<<' ';cout<<endl;
}
#undef query
// with ? live disappeared
}

namespace sA{

}

namespace sC{
    
}

namespace sB{
int qans[N];
map<pair<int,int>,int> mp;
int Mquery(int l,int r){
    if(l==0){
        if(~qans[r]) return qans[r];
        return qans[r]=query(l,r);
    }
    else if(mp.count({l,r})){
        return mp[{l,r}];
    }
    return mp[{l,r}]=query(l,r);
}
#define query Mquery
void init(){
}
int L[N],R[N],a[N];
bool locked[N],ban[N];
void find0(int &ll,int &rr){
    int l=0,r=n-1,ans=0;
    while(l<=r){
        int mid=(l+r)>>1;
        if(query(0,mid)>0) r=mid-1,ans=mid;
        else l=mid+1;
    }
    ll=rr=ans;
}
void genside(int &cl,int &cr,int l,int r,int cur,int side,int pos){
    if(side==0){
        cl=pos;
        cr=l-1;
    }
    else{
        cl=r+1;
        cr=pos;
    }
}
void genlr(int &l,int &r,int side,int pos){
    if(side==0){
        l=pos;
    }
    else{
        r=pos;
    }
}
int findside(int L,int R,int cur,int side,int &pos){
    int val=n-1;
    if(side==0){
        int l=0,r=L-1;
        while(l<=r){
            int mid=(l+r)>>1,v=query(mid,R);
            if(v>cur) l=mid+1,pos=mid,val=v;
            else r=mid-1;
        }
    }
    else{
        int l=R+1,r=n-1;
        while(l<=r){
            int mid=(l+r)>>1,v=query(L,mid);
            if(v>cur) r=mid-1,pos=mid,val=v;
            else l=mid+1;
        }
    }
    return val-1;
}
void solve(vector<int> &ans){
    for(int i=0;i<=n;i++) L[i]=R[i]=a[i]=locked[i]=ban[i]=0,qans[i]=-1;
    mp.clear();
    int l=0,r=0;
    find0(l,r);
    L[0]=R[0]=r;
    locked[0]=1;
    ban[r]=1;
    for(int i=1;i<n;){
        int side=0;
        if(l==0) side=1;
        else if(query(0,r)<=i) side=1;
        int pos=0;
        int nxt=findside(l,r,i,side,pos);
        if(nxt==i){
            L[nxt]=R[nxt]=pos;
            locked[nxt]=1;
            ban[pos]=1;
        }
        else{
            for(int j=i;j<=nxt;j++) genside(L[j],R[j],l,r,i,side,pos);
        }
        genlr(l,r,side,pos);
        i=nxt+1;
    }
    ans.resize(n);
    for(int i=0;i<n;i++) ans[L[i]]=i;
}
// i am 
#undef query
}

void init(int c,int t){
    cas=c;
    if(cas==0){
        alive::init();
        return;
    }
    else if(cas>=1 and cas<=3){
        bf::init();
        return;
    }
    else if(cas>=9 and cas<=12){
        sB::init();
        return;
    }
    else{
        alive::init();
        return;
    }

    return;
}
vector<int> perm(int nn){
    n=nn;
    vector<int> ans;

    if(cas==0){
        alive::solve(ans);
    }
    else if(cas>=1 and cas<=3){
        bf::solve(ans);
    }
    else if(cas>=9 and cas<=12){
        sB::solve(ans);
    }
    else{
        alive::solve(ans);
    }

    return ans;
}

// died inside