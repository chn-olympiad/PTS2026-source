#include<iostream>
#include<cstdio>
#include<vector>
#define N 100005
using namespace std;
int c,n,q;
int rootx,rooty,root;
vector<int> g[N];
int fa[N][25],dep[N];
void dfs(int u,int x){
    dep[u]=dep[x]+1;
    fa[u][0]=x;
    for(auto v:g[u]){
        if(v!=x){
            dfs(v,u);
        }
    }
}
void bz(){
    for(int i=1;i<=19;i++){
        for(int j=1;j<=n;j++){
            fa[j][i]=fa[fa[j][i-1]][i-1];
            if(dep[fa[j][i]]>dep[j]) cout<<i<<" "<<j<<" "<<fa[j][i]<<endl;
        }
    }
}
int LCA(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=19;i>=0;i--){
        if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
    }
    for(int i=19;i>=0;i--){
        if(dep[fa[x][i]]!=dep[fa[y][i]]) x=fa[x][i],y=fa[y][i];
    }
    return fa[x][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;
        if(i==1) rootx=x,rooty=y;
        else{
            if(x==rootx||x==rooty) root=x;
            else if(y==rootx||y==rooty) root=y;
        }
        g[x].push_back(y);
        g[y].push_back(x);
    }
    if(c==1){
        cin>>q;
        for(int i=1,s,t,ox,oy,r;i<=q;i++){
            cin>>s>>t>>ox>>oy>>r;
            if(s==t&&r>=1){
                cout<<"1\n";
            }else if(ox==0&&oy==0){
                if((s==root||t==root)&&r>=2) cout<<"1\n";
                else if(r>=3) cout<<"1\n";
                else cout<<"0\n";
            }else if(ox+oy==1){
                if(s==root||t==root){
                    if(r==1) cout<<"1\n";
                    else cout<<"2\n";
                }else{
                    cout<<min(r,3)<<endl;
                }
            }else{
                if(s==root||t==root){
                    if(r==1) cout<<"2\n";
                    else cout<<"4\n";
                }else{
                    if(r==1) cout<<"3\n";
                    else if(r==2) cout<<"7\n";
                    else cout<<"9\n";
                }
            }
        }
    }else if(c==2){
        dfs(1,0);
        bz();
        cin>>q;
        for(int i=1,s,t,ox,oy,r;i<=q;i++){
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                if(s==t) cout<<"1\n";
                else cout<<"0\n";
            }else if(ox+oy==1){
                cout<<"1\n";
            }else{
                cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<endl;
            }
        }
    }
    return 0;
}
