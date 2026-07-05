#include<bits/stdc++.h>
typedef unsigned long long ull;
using namespace std;
bool st;
const ull base=131;
int tp,n,m;vector<int>q[100005];
void sub1(){
    int rt=0;
    for(int i=1;i<=n;i++)if((int)q[i].size()==n-1)rt=i;
    while(m--){
        int s,t,op1,op2,r;cin>>s>>t>>op1>>op2>>r;
        vector<int>tmp1,tmp2;
        if(!op1||s==t)tmp1.emplace_back(s);
        else{
            if(s==rt||t==rt)tmp1.emplace_back(s),tmp1.emplace_back(t);
            else tmp1.emplace_back(s),tmp1.emplace_back(t),tmp1.emplace_back(rt);
        }
        if(!op2||s==t)tmp2.emplace_back(t);
        else{
            if(s==rt||t==rt)tmp2.emplace_back(s),tmp2.emplace_back(t);
            else tmp2.emplace_back(s),tmp2.emplace_back(t),tmp2.emplace_back(rt);
        }
        int ans=0;
        for(auto u:tmp1)for(auto v:tmp2){
            if(u==v)ans+=(r>=1);
            else if(u==rt||v==rt)ans+=(r>=2);
            else ans+=(r>=3);
        }
        cout<<ans<<endl;
    }
}
int fa[100005][20],dep[100005];
void dfs(int x,int f){
    fa[x][0]=f,dep[x]=dep[f]+1;
    for(auto v:q[x])if(v!=f)dfs(v,x);
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=19;i>=0;i--)if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
    if(x==y)return x;
    for(int i=19;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
    return fa[x][0];
}
int dis(int x,int y){
    return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
void sub2(){
    dfs(1,0);
    for(int j=1;j<20;j++)for(int i=1;i<=n;i++)fa[i][j]=fa[fa[i][j-1]][j-1];
    while(m--){
        int s,t,op1,op2,r;cin>>s>>t>>op1>>op2>>r;
        int d=dis(s,t);
        if(!op1&&!op2)cout<<(s==t)<<endl;
        else if(!op1||!op2)cout<<1<<endl;
        else cout<<d<<endl;
    }
}
int mxd[100005],rnk[100005];vector<int>tmp[100005];
ull pw[100005];
void dfs2(int x,int fa){
    mxd[x]=1;for(auto v:q[x])if(v!=fa)dfs2(v,x),mxd[x]=max(mxd[x],mxd[v]+1);
    tmp[mxd[x]].emplace_back(x);
}
struct segment_tree{
    int rt[100005],tot;
    struct node{
        int lc,rc,l,r;ull h;
    }a[4000005],null;
    int getnew(int l,int r){
        a[++tot].l=l,a[tot].r=r;
        return tot;
    }
    void clear(){
        while(tot)a[tot--]=null;
    }
    void update(int x){
        int mid=(a[x].l+a[x].r)>>1;
        a[x].h=1ull*a[a[x].lc].h*pw[a[x].r-mid]+a[a[x].rc].h;
    }
    void insert(int &x,int l,int r,int p){
        if(!x)x=getnew(l,r);
        if(l==r)return a[x].h++,void();
        int mid=(l+r)>>1;
        if(p<=mid)insert(a[x].lc,l,mid,p);
        else insert(a[x].rc,mid+1,r,p);
        update(x);
    }
    int find(int x,int y,int l,int r){
        if(a[x].h==a[y].h)return 0;
        if(l==r)return a[x].h<a[y].h?-1:1;
        int mid=(l+r)>>1,ans=find(a[x].rc,a[y].rc,mid+1,r);
        if(ans!=0)return ans;
        return find(a[x].lc,a[y].lc,l,mid);
    }
    void merge(int &rt,int x,int y,int l,int r){
        if(!x||!y)return void(rt=x|y);
        rt=getnew(l,r);
        if(l==r)return void(a[rt].h=a[x].h+a[y].h);
        int mid=(l+r)>>1;
        merge(a[rt].lc,a[x].lc,a[y].lc,l,mid);
        merge(a[rt].rc,a[x].rc,a[y].rc,mid+1,r);
        update(rt);
    }
}sgt;
bool cmp(int x,int y){
    int p=sgt.find(sgt.rt[x],sgt.rt[y],1,n);
    return p==-1;
}
struct bit{
    int c[100005];
    int lowbit(int i){
        return i&-i;
    }
    void add(int x,int v){
        for(int i=x;i<=n;i+=lowbit(i))c[i]+=v;
    }
    int query(int x){
        int ans=0;
        for(int i=x;i;i-=lowbit(i))ans+=c[i];
        return ans;
    }
}bit;
void build(int rt){
    sgt.clear();
    for(int i=1;i<=n;i++)tmp[i].clear(),bit.c[i]=0;
    dfs2(rt,0);int tot=0;
    for(int i=1;i<=n;i++)if(!tmp[i].empty()){
        for(auto x:tmp[i]){
            sgt.rt[x]=0;
            for(auto v:q[x])if(mxd[v]<mxd[x]){
                sgt.merge(sgt.rt[x],sgt.rt[x],sgt.rt[v],1,n);
            }
        }
        sort(tmp[i].begin(),tmp[i].end(),cmp);
        int lst=0;
        for(auto x:tmp[i]){
            if(!lst||sgt.find(sgt.rt[lst],sgt.rt[x],1,n)==-1)rnk[x]=++tot;
            else rnk[x]=tot;
            lst=x;
            bit.add(rnk[x],1);
        }
        for(auto x:tmp[i]){
            sgt.insert(sgt.rt[x],1,n,rnk[x]);
        }
    }
    //cout<<"test: "<<<<endl;
    //if(bit.query(rnk[rt])-bit.query(rnk[rt]-1)!=1){
    //    cout<<"ERROR"<<endl;exit(0);
    //}
}
void sub3(){
    pw[0]=1;for(int i=1;i<=n;i++)pw[i]=1ull*base*pw[i-1];
    while(m--){
        int s,t,op1,op2,r;cin>>s>>t>>op1>>op2>>r;
        build(s);//for(int i=1;i<=n;i++)cout<<rnk[i]<<" ";cout<<endl;
        cout<<((bit.query(rnk[s])-bit.query(rnk[t]))<r)<<endl;
    }
}
bool ed;
signed main(){
    //cerr<<1.0*(&ed-&st)/1024/1024<<endl;
    //system("diff industry12.ans industry.out");exit(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>tp>>n;for(int i=1,u,v;i<n;i++)cin>>u>>v,q[u].emplace_back(v),q[v].emplace_back(u);
    cin>>m;
    if(tp==1)return sub1(),0;
    if(tp==2)return sub2(),0;
    //if(tp==7||tp==8)
        return sub3(),0;
}
