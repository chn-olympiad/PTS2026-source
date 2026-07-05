#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef unsigned long long uLL;
typedef __int128 lint;
const int N=1e5+10;

int n,q,qs[N],qt[N],qo1[N],qo2[N],qr[N];
int tot,dfn[N],pa[N],lg[N],st[N][20],dep[N];
vector<int> G[N];

int get(int x,int y){
    if(dfn[x]<dfn[y]) return x;
    return y;
}
void init_dfs(int x,int fa){
    pa[x]=fa; dep[x]=dep[fa]+1;
    st[dfn[x]=++tot][0]=fa;
    for(int y:G[x]) if(y!=fa){
        init_dfs(y,x);
    }
}
int lca(int x,int y){
    if(x==y) return x;
    x=dfn[x],y=dfn[y];
    if(x>y) swap(x,y);
    x++;
    int k=lg[y-x+1];
    return get(st[x][k],st[y-(1<<k)+1][k]);
}
void read(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    cin>>q;
    for(int i=1;i<=q;i++){
        cin>>qs[i]>>qt[i]>>qo1[i]>>qo2[i]>>qr[i];
    }
    tot=0;
    init_dfs(1,0);
    lg[0]=-1;
    for(int i=1;i<=n;i++) lg[i]=lg[i>>1]+1;
    for(int j=1;j<20;j++){
        for(int i=1;i+(1<<j)-1<=n;i++){
            st[i][j]=get(st[i][j-1],st[i+(1<<(j-1))][j-1]);
        }
    }
}
namespace sub1{
    int rt;
    void find_rt(){
        for(int i=1;i<=n;i++) if(G[i].size()==n-1) rt=i;
    }
    int f(int x,int y){
        if(x==y) return 1;
        if(x==rt) return 2;
        if(y==rt) return 2;
        return 3;
    }
    void sol(){
        find_rt();
        for(int i=1;i<=q;i++){
            int lc=lca(qs[i],qt[i]);
            vector<int> H; H.push_back(lc);
            for(int x=qs[i];x!=lc;x=pa[x]) H.push_back(x);
            for(int x=qt[i];x!=lc;x=pa[x]) H.push_back(x);
            int ans=0;
            for(int x:H) for(int y:H){
                if(qo1[i]==0 && x!=qs[i]) continue;
                if(qo2[i]==0 && y!=qt[i]) continue;
                ans+=(f(x,y)<=qr[i]);
            }
            cout<<ans<<'\n';
        }
    }
}

namespace sub2{
    void sol(){
        for(int i=1;i<=q;i++){
            int s=qs[i],t=qt[i];
            if(qo1[i]==1 && qo2[i]==1){
                cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
            }
            if(qo1[i]==1 && qo2[i]==0){
                cout<<"1\n";
            }
            if(qo1[i]==0 && qo2[i]==1){
                cout<<"1\n";
            }
            if(qo1[i]==0 && qo2[i]==0){
                cout<<(s==t)<<'\n';
            }
        }
    }
}

namespace sub3{
    mt19937_64 rnd('g'+'s'+'w');
    struct node{
        int ls,rs,cnt,val;
        uLL R;
    }T[N<<2];
    set<int> st[N<<2];
    int rt,cnt,pa[N],bel[N];
    int cmp_less(lint a,lint b){return a>b;}
    int cmp(int x,int y){
        vector<int> Hx,Hy;
        for(int i:G[x]) if(i!=pa[x]) Hx.push_back(T[bel[i]].val);
        for(int i:G[y]) if(i!=pa[y]) Hy.push_back(T[bel[i]].val);
        sort(Hx.begin(),Hx.end(),cmp_less);
        sort(Hy.begin(),Hy.end(),cmp_less);
        int len=min((int)(Hx.size()),(int)(Hy.size()));
        for(int i=0;i<len;i++){
            if(Hx[i]>Hy[i]) return 1;
            if(Hx[i]<Hy[i]) return -1;
        }
        if(Hx.size()>Hy.size()) return 1;
        if(Hx.size()<Hy.size()) return -1;
        return 0;
    }
    int newnode(){
        ++cnt;
        T[cnt].ls=T[cnt].rs=0,T[cnt].cnt=0;
        T[cnt].R=rnd();
        return cnt;
    }
    void split(int x,int pos,int w,int &l,int &r){
        if(!x){l=r=0; return ;}
        if(cmp(*st[x].begin(),pos)>=w){
            l=x;
            split(T[x].rs,pos,w,T[x].rs,r);
        }else{
            r=x;
            split(T[x].ls,pos,w,l,T[x].ls);
        }
    }
    int merge(int x,int y){
        if(!x || !y) return x+y;
        if(T[x].R>T[y].R){
            T[x].rs=merge(T[x].rs,y);
            return x;
        }else{
            T[y].ls=merge(x,T[y].ls);
            return y;
        }
        return -1;
    }
    void out(int x){
        if(!x) return ;
        out(T[x].ls);
        cout<<"out::"<<x<<' '<<T[x].ls<<' '<<T[x].rs<<' '
        <<T[x].val<<' '<<T[x].cnt<<' '<<(*st[x].begin())<<' '<<cmp(*st[x].begin(),4)<<'\n';
        out(T[x].rs);
    }
    int wcnt;
    void pushval(int x){
        if(!x) return ;
        pushval(T[x].rs);
        T[x].val=++wcnt;
        pushval(T[x].ls);
    }
    vector<int> Q[N];
    void add(int x,int fa){
        // cout<<"add::"<<x<<' '<<fa<<'\n';
        pa[x]=fa;
        int a,b,c;
        split(rt,x,0,a,c);
        split(a,x,1,a,b);
        if(b==0) b=newnode();
        T[b].cnt++; bel[x]=b; st[b].insert(x);

        rt=merge(a,merge(b,c));

        wcnt=0; pushval(rt);
        // for(int i=1;i<=n;i++) cout<<T[bel[i]].val<<' '; cout<<'\n';
    }
    void del(int x,int fa){
        // cout<<"del::"<<x<<' '<<fa<<'\n';
        int a,b,c;
        split(rt,x,0,a,c);
        split(a,x,1,a,b);
        if(b==0) assert(0);
        T[b].cnt--; bel[x]=0; st[b].erase(x);

        if(T[b].cnt==0) rt=merge(a,c);
        else rt=merge(a,merge(b,c));

        pa[x]=0;
        wcnt=0; pushval(rt);
        // for(int i=1;i<=n;i++) cout<<T[bel[i]].val<<' '; cout<<'\n';
    }
    void dfs1(int x,int fa){
        for(int y:G[x]) if(y!=fa){
            dfs1(y,x);
        }
        add(x,fa);
    }
    int qans[N];
    void dfs2(int x,int fa){
        for(int p:Q[x]){
            int cnt=0;
            for(int i=1;i<=n;i++) cnt+=(T[bel[i]].val>T[bel[qt[p]]].val);
            qans[p]=(cnt+1<=qr[p]);
        }
        int sum=0;
        for(int i=1;i<=cnt;i++) sum+=T[i].cnt;
        for(int y:G[x]) if(y!=fa){
            del(x,0),del(y,x);
            add(x,y),add(y,0);
            dfs2(y,x);
            del(y,0),del(x,y);
            add(y,x),add(x,0);
        }
    }
    void sol(){
        // for(int i=1;i<=q;i++) qans[i]=-1;
        for(int i=1;i<=q;i++) Q[qs[i]].push_back(i);
        dfs1(1,0);
        dfs2(1,0);
        for(int i=1;i<=q;i++) cout<<qans[i]<<'\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int tid;
    cin>>tid;
    read();
    if(tid==1) sub1::sol();
    else if(tid==2) sub2::sol();
    else if(3<=tid && tid<=11) sub3::sol();
    else sub2::sol();

    cerr<<1.0*clock()/CLOCKS_PER_SEC<<'\n';
    return 0;
}