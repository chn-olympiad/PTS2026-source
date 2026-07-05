#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
#define N 101114
int tc,n,q,f[N][21],dep[N];
vector<int>to[N];
void init(int x,int fa){
    dep[x]=dep[fa]+1;
    f[x][0]=fa;rep(i,1,20)f[x][i]=f[f[x][i-1]][i-1];
    for(int y:to[x]){
        if(y==fa)continue;
        init(y,x);
    }
}
int lca(int x,int y){
    if(x==y)return x;if(dep[x]<dep[y])swap(x,y);
    per(i,20,0){if(dep[f[x][i]]>=dep[y]){x=f[x][i];}}
    if(x==y)return x;
    per(i,20,0){if(f[x][i]!=f[y][i]){x=f[x][i];y=f[y][i];}}
    return f[x][0];
}
void gtall(int x,int y,vector<int>&v){
    int l=lca(x,y);
    while(x!=l){v.push_back(x);x=f[x][0];}
    while(y!=l){v.push_back(y);y=f[y][0];}
    v.push_back(l);
}
void solve1(){
    cin>>n;
    rep(i,1,n-1){
        int u,v;cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    init(1,0);
    int rt=0;
    rep(i,1,n)if(to[i].size()==n-1)rt=i;
    cin>>q;
    while(q--){
        int x,y,op1,op2,r;
        cin>>x>>y>>op1>>op2>>r;
        vector<int>xx,yy;
        xx.clear();yy.clear();
        if(!op1){xx.push_back(x);}
        else{gtall(x,y,xx);}
        if(!op2){yy.push_back(y);}
        else{gtall(x,y,yy);}
        int s=0;
        for(int u:xx){for(int v:yy){
            if(u==rt){
                if(v==rt){s++;}
                else{if(r>=2){s++;}}
            }
            else{
                if(u==v){
                    s++;
                }
                else{
                    if(v==rt){
                        if(r>=2){s++;}
                    }
                    else{
                        if(r>=3){s++;}
                    }
                }
            }
        }}
        cout<<s<<'\n';
    }
    return;
}
int dis(int x,int y){
    return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
void solve2(){
    cin>>n;
    rep(i,1,n-1){
        int u,v;cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    init(1,0);
    cin>>q;
    while(q--){
        int x,y,op1,op2,r;
        cin>>x>>y>>op1>>op2>>r;
        if((!op1)&&(!op2)){
            if(x==y){cout<<1<<'\n';}
            else{cout<<0<<'\n';}
        }
        else{
            if(op1&&op2){cout<<dis(x,y)<<'\n';}
            else{cout<<1<<'\n';}
        }
    }
}
vector<int>gui[N];
int bk[2010][2010],tot,cmp[2010][2010],ID,p[2010][2010],rk[2010][2010];
int comp(int x,int y){
    if(cmp[x][y]<=1){return cmp[x][y];}
    if(x==y){cmp[x][y]=0;return 0;}
    rep(i,0,min((int)gui[x].size(),(int)gui[y].size())-1){
        int tmp=comp(gui[x][i],gui[y][i]);
        if(tmp){
            cmp[x][y]=tmp;cmp[y][x]=-tmp;
            return tmp;
        }
    }
    if(gui[x].size()==gui[y].size()){
        cmp[x][y]=cmp[y][x]=0;
        return 0;
    }
    if(gui[x].size()<gui[y].size()){
        cmp[x][y]=1;
    }
    else{cmp[x][y]=-1;}
    cmp[y][x]=-cmp[x][y];
    return cmp[x][y];
}
bool compp(int x,int y){
    return comp(bk[ID][x],bk[ID][y])<=0;
}
void calc(int x,int fa,int id){
    bk[id][x]=++tot;
    for(int y:to[x]){
        if(y==fa)continue;
        calc(y,x,id);
        gui[bk[id][x]].push_back(bk[id][y]);
    }
    sort(gui[bk[id][x]].begin(),gui[bk[id][x]].end(),compp);
}
void solve5678(){
    memset(cmp,0x1f,sizeof(cmp));
    cin>>n;
    rep(i,1,n-1){
        int u,v;cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    init(1,0);
    rep(i,1,n){
        memset(cmp,0x1f,sizeof(cmp));
        tot=0;
        rep(i,0,n){gui[i].clear();}
        ID=i;
        calc(i,0,i);
        rep(j,1,n){p[i][j]=j;}
        sort(p[i]+1,p[i]+n+1,compp);
        rep(j,1,n){
            if(j==1){rk[i][p[i][j]]=1;continue;}
            if(comp(bk[i][p[i][j-1]],bk[i][p[i][j]])==0){
                rk[i][p[i][j]]=rk[i][p[i][j-1]];
            }
            else{
                rk[i][p[i][j]]=j;
            }
        }
    }
    cin>>q;
    while(q--){
        int x,y,op1,op2,r;
        cin>>x>>y>>op1>>op2>>r;
        vector<int>xx,yy;
        xx.clear();yy.clear();
        if(!op1){xx.push_back(x);}
        else{gtall(x,y,xx);}
        if(!op2){yy.push_back(y);}
        else{gtall(x,y,yy);}
        int s=0;
        for(int u:xx)for(int v:yy){
            if(rk[u][v]<=r){s++;}
        }
        cout<<s<<'\n';
    }
    return;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>tc;
    if(tc==1){solve1();return 0;}
    if(tc==2){solve2();return 0;}
    if(5<=tc&&tc<=8){solve5678();return 0;}
}