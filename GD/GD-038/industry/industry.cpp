#include <bits/stdc++.h>
using namespace std;

#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define fd(i,r,l) for(int i=(r);i>=(l);--i)
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define pi pair<int,int>
#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define Size(x) ((int)x.size())

int cid;

const int N=1e5+5;

int n,m;

vi G[N];

int dep[N];
int fa[N][17];

void init(int x,int y) {
    dep[x]=dep[y]+1;
    fa[x][0]=y;
    fo(i,1,16) fa[x][i]=fa[fa[x][i-1]][i-1];
    for(int v:G[x]) if(v!=y) {
        init(v,x);
    }
} 
int lca(int x,int y) {
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=dep[x]-dep[y],j=0;i;i>>=1,++j) if(i&1) x=fa[x][j];
    if(x==y) return x;
    fd(i,16,0) if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
    return fa[x][0];
}
int dis(int x,int y) {
    return dep[x]+dep[y]-2*dep[lca(x,y)];
}

vi son[N];
int hei[N],val[N],id;
vi p[N];
void dfs(int x,int y) {
    son[x].clear();
    hei[x]=1;
    for(int v:G[x]) if(v!=y) {
        dfs(v,x);
        son[x].pb(v);
        hei[x]=max(hei[v]+1,hei[x]);
    }
    p[hei[x]].pb(x);
}

void number(vi &p,int l,int r,int d) {
    int flag=0;
    fo(i,l,r) if(Size(son[p[i]])>d) {flag=1; break;}
    if(!flag) {
        ++id;
        fo(i,l,r) val[p[i]]=id;
        return;
    } 
    sort(p.begin()+l,p.begin()+r+1,[&](int x,int y) {
        if((d>=Size(son[x]))!=(d>=Size(son[y]))) return (d>=Size(son[x])) > (d>=Size(son[y]));
        if(d>=Size(son[x])) return x<y;
        return val[son[x][d]]<val[son[y][d]];
    });
    int lst=0;
    fo(i,l,r) if(Size(son[p[i]])>d) {
        if(i>l) number(p,l,i-1,d+1);
        lst=i;
        break;
    }
    fo(i,lst+1,r) if(val[son[p[i]][d]]!=val[son[p[i-1]][d]]) {
        number(p,lst,i-1,d+1);
        lst=i;
    }
    number(p,lst,r,d+1);
}

void Main() {
    cin>>n;
    fo(i,1,n-1) {
        int u,v; 
        cin>>u>>v;
        G[u].pb(v),G[v].pb(u);
    }

    init(1,0);

    cin>>m;

    if(cid==1) {
        int rt=0;
        fo(i,1,n) if(Size(G[i])==n-1) rt=i;
        fo(i,1,m) {
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            int ans=0;
            int u=s,v=s;
            if(o1) v=t;
            while(1) {
                if(dep[u]<dep[v]) swap(u,v);

                int x=t,y=t;
                if(o2) x=s;
                while(1) {
                    if(dep[x]<dep[y]) swap(x,y);
                    if(u==rt) {
                        if(r==1) ans+=x==rt;
                        else ans++;
                    }    
                    else {
                        if(r==1) ans+=x==u;
                        else if(r==2) ans+=(x==u||x==rt);
                        else ans++;
                    }
                    if(x==y) break;
                    x=fa[x][0];
                }

                if(u==v) break;
                u=fa[u][0];
            }
            cout<<ans<<'\n';
        } 
        return; 
    }

    fo(i,1,m) {
        int s,t,o1,o2,r;
        cin>>s>>t>>o1>>o2>>r;
        if(r==1) {
            if(o1 && o2) cout<<dis(s,t)+1<<'\n';
            else if(!o1 && !o2) cout<<(s==t)<<'\n';
            else cout<<"1\n";
            continue;
        }
        fo(i,1,n) p[i].clear(),son[i].clear();
        dfs(s,0);
        id=0;
        fo(i,1,n) {
            for(auto j:p[i]) sort(son[j].begin(),son[j].end(),[](int x,int y) {return val[x]>val[y];});
            number(p[i],0,Size(p[i])-1,0);
        }
        int ans=1;
        fo(i,1,n) if(val[i]>val[t]) ++ans;
        if(ans<=r) cout<<"1\n";
        else cout<<"0\n";
        // fo(i,1,n) cout<<val[i]<<' ';

    }
}

signed main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);   

    ios::sync_with_stdio(0); cin.tie(0);

    int t=1;

    cin>>cid;

    // cin>>t;

    while(t--) Main();
}