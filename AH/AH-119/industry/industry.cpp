#include<bits/stdc++.h>
using namespace std;
const int N=2e3+10;
int c,n,m,f[N][N];
vector<int> t[N];
bool fa[N];
void tree(int root,int i){
    int s=t[i].size();
    fa[i]=true;
    f[root][i]=1;
    for(int j=0;j<s;j++){
        if(!fa[t[i][j]]){
            tree(root,t[i][j]);
            f[root][i]=max(f[root][i],f[root][t[i][j]]+1);
        }
    }
    fa[i]=false;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    if(n<N){
        for(int i=1;i<=n;i++){
            tree(i,i);
            int a=f[i][i]+1;
            for(int j=1;j<=n;j++){
                f[i][j]=a-f[i][j];
            }
        }
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0)cout<<(f[s][t]<=r);
            cout<<"\n";
        }
    }

    return 0;
}
