#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;

const int N=1e5+5;
const int M=2005;


vector<int> g[N];
int C,n,m;
int du[N];
int K;
vector<int> group[M];
int dst[N];
int cmp[M][M];
int fath[N];

void dfs2(const int &u,const int &fa){
    dst[u]=0;
    fath[u]=fa;
    for(int v:g[u]){
        if(v==fa)continue;
        dfs2(v,u);
        dst[u]=max(dst[u],dst[v]+1);
    }
    group[dst[u]].push_back(u);
}

int f(const int &x,const int &y){
    if(x==y)return 1;
    if(x==K)return 2;
    if(y==K)return 2;
    return 3;
}

int fa[N][20];
int dep[N];
void dfs(int u){
    for(int v:g[u]){
        if(v==fa[u][0])continue;
        fa[v][0]=u;
        dep[v]=dep[u]+1;
        for(int k=1;k<20;k++){
            fa[v][k]=fa[fa[v][k-1]][k-1];
        }
        dfs(v);
    }
}

bool vis[N];

bool vis2[N];
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=19;i>=0;i--){
        if(dep[fa[x][i]]>=dep[y]){
            x=fa[x][i];
        }
    }
    if(x==y)return x;
    for(int i=19;i>=0;i--){
        if(fa[x][i]!=fa[y][i]){
            x=fa[x][i],y=fa[y][i];
        }
    }
    return fa[x][0];
}

int getDst(int x,int y){
    return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}

bool cmp2(const int &x,const int &y){
    return cmp[x][y]==1;
}

int comp(vector<int> x,vector<int> y){
    sort(x.begin(),x.end(),cmp2);
    sort(y.begin(),y.end(),cmp2);
    int lx=x.size(),ly=y.size();
    for(int i=0;i<min(lx,ly);i++){
        if(cmp[x[i]][y[i]]==1)return 1;
        if(cmp[x[i]][y[i]]==-1)return -1;
    }
    if(lx<ly)return -1;
    return lx!=ly;
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C>>n;
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
        du[u]++,du[v]++;
    }
    for(int i=1;i<=n;++i){
        if(du[i]==n-1)K=i;
    }
    if(C==2){
        dep[1]=1;
        dfs(1);
    }
    cin>>m;
    for(int i=1,s,t,ox,oy,r;i<=m;++i){
        cin>>s>>t>>ox>>oy>>r;
        if(C==1){
            vector<int> X,Y;
            if(ox==0)X.push_back(s);
            else{
                X.push_back(s);
                if(s!=t)X.push_back(t);
                if(s!=K && t!=K)X.push_back(K);
            }
            if(oy==0)Y.push_back(t);
            else{
                Y.push_back(s);
                if(s!=t)Y.push_back(t);
                if(s!=K && t!=K)Y.push_back(K);
            }
            int ans=0;
            for(int x:X){
                for(int y:Y){
                    ans+=f(x,y)<=r;
                }
            }
            cout<<ans<<'\n';
        }else if(C==2){
            if(ox==0 && oy==0){
                cout<<(s==t)<<'\n';
            }else if(ox==1 && oy==0){
                cout<<1<<'\n';
            }else if(ox==0 && oy==1){
                cout<<1<<'\n';
            }else{
                cout<<getDst(s,t)<<'\n';
            }
        }else{
            for(int i=0;i<M;i++){
                group[i].clear();
            }
            // cout<<s<<"   "<<t<<endl;
            dfs2(s,0);
            for(int num:group[0]){
                for(int num2:group[0]){
                    cmp[num][num2]=0;
                    // cout<<num<<","<<num2<<": "<<cmp[num][num2]<<endl;
                }
            }
            // cout<<"-----"<<endl;
            for(int i=1;i<=dst[s];++i){
                for(int x:group[i]){
                    for(int y=1;y<=n;++y){
                        if(dst[y]<=i){
                            vector<int> X,Y;
                            for(int xx:g[x]){
                                if(xx!=fath[x])X.push_back(xx);
                            }
                            for(int yy:g[y]){
                                if(yy!=fath[y])Y.push_back(yy);
                            }
                            cmp[x][y]=comp(X,Y);
                            cmp[y][x]=-1*cmp[x][y];
                            // cout<<x<<","<<y<<": "<<cmp[x][y]<<","<<X.size()<<","<<Y.size()<<endl;
                        }
                        
                    }
                }
            }
            int cnt=1;
            for(int z=1;z<=n;z++){
                cnt+=(cmp[z][t]==1);
            }
            cout<<(cnt<=r)<<'\n';
        }
    }
    return 0;
}
/*

2
3
1 2
2 3
2


*/