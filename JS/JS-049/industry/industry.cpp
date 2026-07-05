#include <bits/stdc++.h>
using namespace std;
const int N = 1e5+10;
int C,n,m;
vector<int> ver[N];
namespace S1{
    void solve(){
        int rt;
        for(int i=1;i<=n;i++)
            if(n==2||ver[i].size()>1){
                rt=i;
                break;
            }
        while(m--){
            int s,t,opx,opy,r;
            cin>>s>>t>>opx>>opy>>r;
            int a[4],b[4],ta=0,tb=0,cnt=0;
            if(opx==0){
                ta=1;
                a[1]=s;
            }
            else{
                if(s==t){
                    ta=1;
                    a[1]=s;
                }
                else{
                    if(s==rt||t==rt){
                        ta=2;
                        a[1]=s;
                        a[2]=t;
                    }
                    else{
                        ta=3;
                        a[1]=s;
                        a[2]=t;
                        a[3]=rt;
                    }
                }
            }
            if(opy==0){
                tb=1;
                b[1]=t;
            }
            else{
                if(s==t){
                    tb=1;
                    b[1]=s;
                }
                else{
                    if(s==rt||t==rt){
                        tb=2;
                        b[1]=s;
                        b[2]=t;
                    }
                    else{
                        tb=3;
                        b[1]=s;
                        b[2]=t;
                        b[3]=rt;
                    }
                }
            }
            for(int i=1;i<=ta;i++){
                for(int j=1;j<=tb;j++){
                    int val;
                    if(a[i]==b[j]) val=1;
                    else if(a[i]==rt) val=2;
                    else{
                        if(b[j]==rt) val=2;
                        else val=3;
                    }
                    if(val<=r) cnt++;
                }
            }
            cout<<cnt<<endl;
        }
    }
}
namespace S2{
    int dep[N],fa[N][20];
    void dfs(int x){
        for(int y:ver[x]){
            if(y==fa[x][0]) continue;
            dep[y]=dep[x]+1;
            fa[y][0]=x;
            dfs(y);
        }
    }
    int lca(int x,int y){
        if(dep[x]<dep[y]) swap(x,y);
        int dd=dep[x]-dep[y];
        for(int i=0;dd;i++,dd>>=1)
            if(dd&1) x=fa[x][i];
        if(x==y) return x;
        for(int c=19;c>=0;c--){
            if(fa[x][c]!=fa[y][c]){
                x=fa[x][c];
                y=fa[y][c];
            }
        }
        return fa[x][0];
    }
    void solve(){
        dep[1]=1;
        dfs(1);
        for(int c=1;c<20;c++){
            for(int i=1;i<=n;i++){
                fa[i][c]=fa[fa[i][c-1]][c-1];
            }
        }
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                if(s==t) cout<<1<<endl;
                else cout<<0<<endl;
            }
            else if(ox==0||oy==0) cout<<1<<endl;
            else{
                int f=lca(s,t);
                cout<<dep[s]+dep[t]-2*dep[f]+1<<endl;
            }
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        ver[u].push_back(v);
        ver[v].push_back(u);
    }
    cin>>m;
    if(C==1) S1::solve();
    else S2::solve();
    return 0;
}
