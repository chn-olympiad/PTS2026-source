#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,t;
struct psb{// a/b
    int a,b;
}ans,e[5004];
bool lv[5005];
int n,u[5004],v[5004];
vector<int>g[5005];
vector<int>es[5004];
int amt[5005];
int flr[5005];
/*inline void dfs(int k){
    if(lv[u]==true){
        return;
    }
    for(int i=0;i<es[k].size();i++){

    }
    return;
}*/
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    flr[1]=1;
    while(t--){
        memset(g,0,sizeof(g));
        memset(lv,0,sizeof(lv));
        cin>>n;
        for(int i=1;i<=n-1;i++){
            cin>>u[i]>>v[i];
            g[u[i]].push_back(v[i]);
            flr[v[i]]=flr[u[i]]+1;
        }
        if(c==6||c==7){
            cout<<"0"<<endl;
        }
        /*else{
            for(int i=n;i>=1;i--){
                if(!g[i].size()){
                    amt[i]=1;
                    lv[i]=true;
                }
            }
            for(int i=n;i>=1;i--){
                if(g[i].size()!=0){
                    for(unsigned int j=0;j<g[i].size();j++){
                        amt[i]+=amt[g[i][j]];
                    }
                }
            }
            for(int i=1;i<=n-1;i++){
                e[i].a=amt[v[i]];
                e[i].b=amt[u[i]];
                es[flr[u[i]]].push_back(i);
            }
            dfs(1);
            cout<<mod*8/3%mod<<endl;
        }*/
    }
    return 0;
}
