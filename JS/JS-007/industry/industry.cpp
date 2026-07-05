#include<bits/stdc++.h>
#define REP(i,a,n) for(int i=(a);i<(int)(n);++i)
#define pb push_back
#define pii pair<int,int>
#define all(v) v.begin(),v.end()
#define over(x) {cout<<(x)<<'\n';return;}
using namespace std;
int ID,n;
vector<int>v[100005],V[100005];
int dfn[200005],sz[200005],mx[200005],Mx[200005];
vector<pii>T[200005];
int rk[200005][3];
int fa[200005],rev[200005];
int st[20][200005],dep[200005];
int an[200005][20];
int tot;
int getmax(int x,int y){
    return dep[x]<dep[y]? x:y;
}
int getlca(int x,int y){
    if(x==y)return x;
    if((x=dfn[x])>(y=dfn[y]))swap(x,y);
    int s=__lg(y-(++x)+1);
    return getmax(st[s][x],st[s][y-(1<<s)+1]);
}
void dfs(int x,int pre,int d){
    dep[x]=d;
    dfn[x]=tot++;sz[x]=1;rev[dfn[x]]=x;
    st[0][dfn[x]]=pre;
    mx[x]=0;fa[x]=pre;
    an[x][0]=pre;
    for(int i=0;(1<<(i+1))<=d;++i)an[x][i+1]=an[an[x][i]][i];
    int m1=-1,m2=-1;
    for(auto i:v[x])if(i!=pre){
        dfs(i,x,d+1);
        if(m1<mx[i])m2=m1,m1=mx[i];
        else m2=max(m2,mx[i]);
        sz[x]+=sz[i];
        mx[x]=max(mx[x],mx[i]+1);
        V[x].pb(dfn[i]);
    }
    T[mx[x]].pb({x,x? 0:2});
    for(auto i:v[x])if(i!=pre){
        if(mx[i]==m1)Mx[i]=m2+1;
        else Mx[i]=m1+1;
    }
}
int getdis(int x,int y){
    return dep[x]+dep[y]-2*dep[getlca(x,y)];
}
int getnxt(int x,int y){
    // if(dfn[y]<=dfn[x]||dfn[y]>=dfn[x]+sz[x])cerr<<"???"<<endl;
    y=dfn[y];
    auto it=lower_bound(all(V[x]),y+1);
    // if(getdis(x,rev[y])!=dep[rev[y]]-dep[x])cerr<<"?"<<endl;
    // if(getlca(rev[y],x)!=x)cerr<<"?"<<endl;
    // if(it==V[x].begin())cerr<<"??"<<endl;
    int Z=rev[*--it],Y=rev[y];
    // cerr<<x<<' '<<Y<<' '<<z<<endl;
    // if(getdis(Z,x)+getdis(Z,Y)!=getdis(x,Y))cerr<<"NO"<<endl;
    return rev[*it];
}
void dfs2(int x,int pre){
    if(!x)Mx[x]=-1;
    if(x)T[Mx[x]].pb({x,1}),T[max(Mx[x]+1,mx[x])].pb({x,2});
    for(auto i:v[x])if(i!=pre){
        Mx[i]=max(Mx[i],Mx[x]+1);
        dfs2(i,x);
    }
}
map<int,int>son[10000005];
vector<pii>add[10000005];
int lst;
void dfstrie(int x){
    // cout<<x<<endl;
    lst-=add[x].size();
    for(auto y:add[x])rk[y.first][y.second]=lst;
    for(auto P:son[x])dfstrie(P.second);
}
struct queries{
    int o1,o2,y,r,id;
};
vector<queries>qr[200005];
int ans[200005];
struct BIT{
    int b[300005];
    void init(){
        REP(i,0,n*3+1)b[i]=0;
    }
    void add(int x,int y){
        // cout<<(y>0? '+':'-')<<' '<<x<<endl;
        ++x;while(x<=n*3)b[x]+=y,x+=x&-x;
    }
    int ask(int x){
        // cout<<'?'<<x<<' ';
        int res=0;while(x)res+=b[x],x-=x&-x;
        // cout<<res<<endl;
        return res;
    }
}B;
int ask(int x,int y){
    int op=x==y? 2:(dfn[x]>=dfn[y]&&dfn[x]<dfn[y]+sz[y]? 1:0),z=dfn[x]>dfn[y]&&dfn[x]<dfn[y]+sz[y]? getnxt(y,x):y;
    // if(getdis(x,z)+getdis(y,z)!=getdis(x,y))cerr<<"shit"<<endl;
    // cerr<<'!'<<x<<' '<<y<<' '<<op<<' '<<z<<' '<<B.ask(rk[z][op])<<endl;
    return B.ask(rk[z][op]);
}
int ask2(int x,int y,int R){
    if(ask(x,y)<=R)return getdis(x,y)+1;
    int l=getlca(x,y);
    if(ask(x,l)<=R){
        for(int i=20;i>=0;--i)if(dep[y]-(1<<i)>=dep[l]){
            if(ask(x,an[y][i])>R)y=an[y][i];
        }
        return getdis(x,y);
    }else{
        y=x;
        for(int i=20;i>=0;--i)if(dep[y]-(1<<i)>=dep[l]){
            if(ask(x,an[y][i])<=R)y=an[y][i];
        }
        return getdis(x,y)+1;
    }
}
void dfs3(int x,int pre){
    B.add(rk[x][2],1);
    for(auto Q:qr[x]){
        if(Q.o2==0)ans[Q.id]=ask(x,Q.y)<=Q.r;
        else ans[Q.id]=ask2(x,Q.y,Q.r);
    }
    B.add(rk[x][2],-1);
    for(auto i:v[x])if(i!=pre){
        B.add(rk[i][0],-1);
        B.add(rk[i][1],1);
        dfs3(i,x);
        B.add(rk[i][0],1);
        B.add(rk[i][1],-1);
    }
}
void Main(){
    cin>>ID>>n;lst=(n-1)*2+n;
    REP(i,1,n){
        int x,y;
        cin>>x>>y;
        --x,--y;
        v[x].pb(y);v[y].pb(x);
    }
    int ok=-1;
    REP(i,0,n)if(v[i].size()==n-1)ok=i;
    if(ok!=-1){
        int q;cin>>q;
        while(q--){
            int x,y,o1,o2,r;
            cin>>x>>y>>o1>>o2>>r;
            --x,--y;
            vector<int>X,Y;
            if(o1==0)X.pb(x);
            else{
                X.pb(x);
                if(x!=y)X.pb(y);
                if(x!=ok&&y!=ok)X.pb(ok);
            }
            if(o2==0)Y.pb(y);
            else{
                Y.pb(x);
                if(x!=y)Y.pb(y);
                if(x!=ok&&y!=ok)Y.pb(ok);
            }
            int ans=0;
            for(auto i:X){
                for(auto j:Y){
                    int dis=1;
                    if(i==j)dis=1;
                    else if(i!=ok&&j!=ok)dis=3;
                    else dis=2;
                    ans+=dis<=r;
                }
            }
            cout<<ans<<'\n';
        }
        return;
    }
    dfs(0,-1,0);dfs2(0,-1);
    REP(j,0,__lg(n)){
        REP(i,1,n-(1<<(j+1))+1){
            st[j+1][i]=getmax(st[j][i],st[j][i+(1<<j)]);
        }
    }
    REP(i,0,n)REP(j,0,3)rk[i][j]=-1;
    REP(i,0,n+1)if(T[i].size()){
        REP(j,0,tot)son[j].clear(),add[j].clear();
        tot=2;
        for(auto P:T[i]){
            vector<int>r;
            int x=P.first,op=P.second,y=op==1? fa[x]:x;
            // cout<<i<<' '<<x<<' '<<op<<endl;
            for(auto i:v[y]){
                if(i==fa[y]){
                    if(op!=0)r.pb(-rk[y][1]);
                }else if(i!=x){
                    r.pb(-rk[i][0]);
                }
            }
            sort(all(r),greater<int>());
            // for(auto i:r)cout<<-i<<' ';
            // cout<<endl;
            int c=1;
            for(auto i:r){
                if(!son[c].count(i)){
                    son[c][i]=tot++;
                }
                c=son[c][i];
            }
            add[c].pb(P);
        }
        dfstrie(1);
    }
    // cerr<<lst<<endl;
    // REP(i,1,n)cout<<rk[i][0]<<' ';
    // cout<<endl;
    // REP(i,1,n)cout<<rk[i][1]<<' ';
    // cout<<endl;
    // REP(i,0,n)cout<<rk[i][2]<<' ';
    // cout<<endl;
    int q;cin>>q;
    REP(i,0,q){
        int x,y,o1,o2,r;
        cin>>x>>y>>o1>>o2>>r;
        --x,--y,--r;
        if(r==0){
            if(o1&&o2)ans[i]=getdis(x,y)+1;
            else if(o1||o2)ans[i]=1;
            else ans[i]=x==y;
            continue;
        }
        // if(i==79)cerr<<x<<' '<<y<<' '<<r<<endl;
        qr[x].pb({o1,o2,y,r,i});
    }
    B.init();
    REP(i,1,n)B.add(rk[i][0],1);
    dfs3(0,-1);
    REP(i,0,q)cout<<ans[i]<<'\n';
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    Main();return 0;
}