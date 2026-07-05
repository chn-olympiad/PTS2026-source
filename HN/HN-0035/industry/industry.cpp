#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int kmaxn=1e5+10;
int idT,n;
vector<int>to[kmaxn];
int dep[kmaxn],fa[kmaxn];
void dfs(int x,int f){
    fa[x]=f;
    for(int i:to[x]){
        if(i==f)continue;
        dep[i]=dep[x]+1;
        dfs(i,x);
    }
    return ;
}
vector<int>Lca(int x,int y){
    vector<int>r;
    while(x!=y){
        if(dep[x]>dep[y])swap(x,y);
        r.push_back(y);y=fa[y];
    }
    r.push_back(x);
    return r;
}
int L[kmaxn];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>idT;
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    dfs(1,0);
    int M;
    cin>>M;
    while(M--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vector<int>P0,P1;
        if(ox){
            P0=Lca(s,t);
        }else{
            P0.push_back(s);
        }
        if(oy){
            P1=Lca(s,t);
        }else{
            P1.push_back(t);
        }
        int ans=0;
        if(r==1){
            for(int i:P0)L[i]++;
            for(int i:P1)ans+=(L[i]);
            for(int i:P0)L[i]--;
            cout<<ans<<"\n";
            continue;
        }
        for(int i:P0){
            for(int j:P1){
//                cout<<i<<" "<<j<<"??\n";
                if(i==j)ans++;
                else{
                    if(r>2)ans++;
                    else if(r==2&&Lca(i,j).size()==2)ans++;
                }
            }
        }
        cout<<ans<<"\n";
    }
    return 0;
}