#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=2005,inf=1e9;
void init(int c,int t){
    return ;
}
int n,l[N],r[N],s=N-2,t=N-1,siz[N];
struct Node{
    int y,s,id;
};
vector<Node>a[N];
void add_edge(int x,int y,int d){
    a[x].push_back(Node{y,d,siz[y]++});
    a[y].push_back(Node{x,0,siz[x]++});
}
namespace Dinic{
    int lst[N],dep[N];
    bool bfs(){
        memset(lst,0,sizeof(lst));
        memset(dep,-1,sizeof(dep));
        queue<int>q;
        q.push(s),dep[s]=0;
        while(!q.empty()){
            int x=q.front();
            q.pop();
            for(Node i:a[x])
                if(i.s&&dep[i.y]<0){
                    dep[i.y]=dep[x]+1;
                    q.push(i.y);
                }
        }
        return dep[t]>=0;
    }
    int dfs(int x,int lim){
        if(x==t) return lim;
        for(int id=lst[x];id<siz[x];id++){
            lst[x]=id;
            Node &i=a[x][id];
            if(!i.s||dep[i.y]!=dep[x]+1) continue ;
            int t=dfs(i.y,min(i.s,lim));
            if(t){
                i.s-=t;
                a[i.y][i.id].s+=t;
                return t;
            }
        }
        return 0;
    }
    void solve(){
        int ans=0,sum;
        while(bfs())
            while(sum=dfs(s,inf)) ans+=sum;
        cout<<"this "<<ans<<'\n';
    }
}
struct ST{
    int l,r;
}tr[N<<3];
void build(int k,int l,int r){
    tr[k]=ST{l,r};
    if(l==r){
        add_edge(k+n,t,1);
        return ;
    }
    int ls=k<<1,rs=ls|1,mid=l+r>>1;
    add_edge(k+n,ls+n,mid-l+1);
    add_edge(k+n,rs+n,r-mid);
    build(ls,l,mid),build(rs,mid+1,r);
}
void update(int k,int l,int r,int x){
    if(l<=tr[k].l&&tr[k].r<=r){
        cout<<x<<' '<<tr[k].l<<' '<<tr[k].r<<' '<<k<<'\n';
        add_edge(x,k+n,1);
        return ;
    }
    int ls=k<<1,rs=ls|1;
    if(l<=tr[ls].r) update(ls,l,r,x);
    if(tr[rs].l<=r) update(rs,l,r,x);
}
int GetAns(int k){
    cout<<k<<' '<<tr[k].l<<' '<<tr[k].r<<'\n';
    if(tr[k].l==tr[k].r) return tr[k].l;
    int ls=k<<1,rs=ls|1;
    for(Node &i:a[k]){
        if(i.y==ls+n&&i.s!=tr[ls].r-tr[ls].l+1){
            i.s++;
            cout<<i.y<<' '<<i.s<<'\n';
            return GetAns(ls);
        }
        if(i.y==rs+n&&i.s!=tr[rs].r-tr[rs].l+1){
            i.s++;
            return GetAns(rs);
        }
        cout<<i.y<<' '<<i.s<<'\n';
    }
    cout<<"No\n";
    exit(0);
}
int addl[N],addr[N];
bool v[N];
void del(int x,int L,int R){
    if(L<=l[x]&&R>=r[x]) v[x]=1;
    else if(!L) l[x]=max(l[x],R);
    else r[x]=min(r[x],L);
}
int x1[N],x2[N];
void build_(int n){
    for(int i=0;i<n-1;i++){
        x1[i]=query(0,i);
        addr[x1[i]]=min(addr[x1[i]],i);
        x2[i]=query(i+1,n-1);
        addl[x2[i]]=max(addl[x2[i]],i+1);
        cout<<x1[i]<<'-'<<x2[i]<<' ';
    }
    cout<<'\n';
    int L=0,R=n-1;
    for(int i=n-1;i>=0;i--){
        add_edge(s,i,1);
        l[i]=L,r[i]=R;
        L=max(L,addl[i]),R=min(R,addr[i]);
    }
    for(int i=0;i<n-1;i++){
        del(x1[i],0,i);
        del(x2[i],i+1,n-1);
    }
    for(int i=0;i<n;i++) cout<<v[i]<<' '<<l[i]<<' '<<r[i]<<'\n';
    cout<<'\n';
    for(int i=0;i<n;i++)
        if(!v[i]) update(1,l[i],r[i],i);
    cout<<n<<'\n';   
}
vector<int>perm(int N){
    n=N;
    vector<int>ans(n,-1);
    for(int i=0;i<N;i++){
        l[i]=0,r[i]=n-1;
        siz[i]=0,a[i].clear();
        addl[i]=0,addr[i]=n-1;
        v[i]=0;
    }
    build(1,0,n-1);
    build_(n);
    Dinic::solve();
    for(int i=0;i<n;i++){
        for(Node j:a[i])
            if(j.y>=n&&!j.s){
                int X=GetAns(j.y-n);
                cout<<"have "<<j.y<<' '<<X<<'\n',ans[X]=i;
            }
    }
    cout<<"this "<<query(0,0)<<'\n';
    for(int i:ans) cout<<i<<' ';
    cout<<'\n';
    return ans;
}