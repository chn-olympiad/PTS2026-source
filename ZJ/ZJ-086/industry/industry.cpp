#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5;
int c,n,x,y,d[N],a[5],b[5],m,s,t,ox,oy,r,lg[N],dep[N],f[25][N],num,head[N],nxt[N<<1],to[N<<1],rt1[N],tot1,rt2[N],tot2,vet[N],pre[N],suf[N],h[N];
vector<int> w[N];
struct Node{
    int v,ls,rs;
}t1[N*50],t2[N*90];
void sub1(){
    for(int i=1;i<n;i++)
        cin>>x>>y, d[x]++, d[y]++;
    int rt=0;
    for(int i=1;i<=n;i++)
        if(d[i]==n-1) rt=i;
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        int siz1=0, siz2=0, rk, ans=0;
        if(ox&&s!=t){
            a[1]=(s!=rt?s:t), a[2]=rt, siz1=2;
            if(s!=rt&&t!=rt) a[++siz1]=t;
        }
        else a[++siz1]=s;
        if(oy&&s!=t){
            b[1]=(t!=rt?t:s), b[2]=rt, siz2=2;
            if(s!=rt&&t!=rt) b[++siz2]=s;
        }
        else b[++siz2]=t;
        for(int i=1;i<=siz1;i++)
            for(int j=1;j<=siz2;j++){
                if(a[i]==rt) rk=(b[j]==rt?1:2);
                else{
                    if(b[j]==a[i]) rk=1;
                    else if(b[j]==rt) rk=2;
                    else rk=3;
                }
                ans+=(rk<=r);
            }
        cout<<ans<<"\n";
    }
}
void add(int x,int y){
    nxt[++num]=head[x], to[num]=y, head[x]=num;
}
void dfs2(int u,int fa){
    f[0][u]=fa, dep[u]=dep[fa]+1;
    for(int i=1;i<=lg[dep[u]];i++)
        f[i][u]=f[i-1][f[i-1][u]];
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        dfs2(v,u);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]>dep[y]) x=f[lg[dep[x]-dep[y]]][x];
    if(x==y) return x;
    for(int i=lg[dep[x]];i>=0;i--)
        if(f[i][x]!=f[i][y]) x=f[i][x], y=f[i][y];
    return f[0][x];
}
int dis(int x,int y){
    int z=lca(x,y);
    return dep[x]+dep[y]-dep[z]-dep[z];
}
void sub2(){
    for(int i=1;i<n;i++)
        cin>>x>>y, add(x,y), add(y,x), lg[i+1]=lg[i+1>>1]+1;
    dfs2(1,0);
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        if(s==t) ox=oy=0;
        if(ox&&oy) cout<<dis(s,t)+1<<"\n";
        else if(ox||oy) cout<<"1\n";
        else cout<<(s==t)<<"\n";
    }
}
void dfs31(int u,int f){
    h[u]=1;
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v==f) continue;
        dfs31(v,u);
        h[u]=max(h[u],h[v]+1);
    }
}
#define mid (l+r>>1)
void build1(int l,int r,int &i){
    i=++tot1;
    if(l==r) return t1[i].v=h[l], void();
    build1(l,mid,t1[i].ls), build1(mid+1,r,t1[i].rs);
}
void build2(int l,int r,int &i){
    i=++tot2;
    if(l==r) return t2[i].v=vet[l], void();
    build2(l,mid,t2[i].ls), build2(mid+1,r,t2[i].rs);
    t2[i].v=t2[t2[i].ls].v+t2[t2[i].rs].v;
}
void upd1(int p,int v,int l,int r,int _i,int &i){
    i=++tot1;
    t1[i]=t1[_i];
    if(l==r) return t1[i].v=v, void();
    return (p<=mid?upd1(p,v,l,mid,t1[_i].ls,t1[i].ls):upd1(p,v,mid+1,r,t1[_i].rs,t1[i].rs));
}
void upd2(int p,int v,int l,int r,int _i,int &i){
    i=++tot2;
    t2[i]=t2[_i];
    if(l==r) return t2[i].v+=v, void();
    if(p<=mid) upd2(p,v,l,mid,t2[_i].ls,t2[i].ls);
    else upd2(p,v,mid+1,r,t2[_i].rs,t2[i].rs);
    t2[i].v=t2[t2[i].ls].v+t2[t2[i].rs].v;
}
int query1(int p,int i){
    int l=1, r=n;
    while(l<r){
        if(p<=mid) r=mid, i=t1[i].ls;
        else l=mid+1, i=t1[i].rs;
    }
    return t1[i].v;
}
int query2(int p,int q,int l,int r,int i){
    if(!i) return 0;
    if(p<=l&&r<=q) return t2[i].v;
    int res=0;
    if(p<=mid) res+=query2(p,q,l,mid,t2[i].ls);
    if(q>mid) res+=query2(p,q,mid+1,r,t2[i].rs);
    return res; 
}
#undef mid
void dfs32(int u,int f,int _h){
    int p=0;
    for(int i=head[u];i;i=nxt[i])
        if(to[i]!=f) vet[++p]=to[i];
    pre[0]=suf[p+1]=_h;
    for(int i=1;i<=p;i++)
        pre[i]=max(pre[i-1],h[vet[i]]);
    for(int i=p;i>=1;i--)
        suf[i]=max(suf[i+1],h[vet[i]]);
    int hu0=query1(u,rt1[u]);
    for(int i=1;i<=p;i++){
        int v=vet[i], hu1=max(pre[i-1],suf[i+1])+1, hv1=max(h[v],hu1+1);
        if(hu0!=hu1&&h[v]!=hv1){
            upd2(hu0,-1,1,n,rt2[u],rt2[v]), upd2(hu1,1,1,n,rt2[v],rt2[v]);
            upd2(h[v],-1,1,n,rt2[v],rt2[v]), upd2(hv1,1,1,n,rt2[v],rt2[v]);
        }
        else if(hu0!=hu1) upd2(hu0,-1,1,n,rt2[u],rt2[v]), upd2(hu1,1,1,n,rt2[v],rt2[v]);
        else if(h[v]!=hv1) upd2(h[v],-1,1,n,rt2[u],rt2[v]), upd2(hv1,1,1,n,rt2[v],rt2[v]);
        upd1(u,hu1,1,n,rt1[u],rt1[v]), upd1(v,hv1,1,n,rt1[v],rt1[v]), w[u].push_back(hu1);
    }
    p=0;
    for(int i=head[u];i;i=nxt[i])
        if(to[i]!=f) dfs32(to[i],u,w[u][p]), p++;
}
void sub3(){
    for(int i=1;i<n;i++)
        cin>>x>>y, add(x,y), add(y,x), d[x]++, d[y]++;
    dfs31(1,0), build1(1,n,rt1[1]);
    for(int i=1;i<=n;i++)
        vet[h[i]]++;
    build2(1,n,rt2[1]);
    dfs32(1,0,0);
    cin>>m;
    int tmp=0;
    while(m--){
        tmp++;
        cin>>s>>t>>ox>>oy>>r;
        if(s==t) cout<<"1\n";
        else{
            int ht=query1(t,rt1[s]);
            cout<<(query2(ht+1,n,1,n,rt2[s])+1<=r)<<"\n";
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>n;
    if(c==1) sub1();
    else if(c==2) sub2();
    else if(c>=3&&c<=11) sub3();
    return 0;
}