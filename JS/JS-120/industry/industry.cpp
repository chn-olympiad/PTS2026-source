#include<bits/stdc++.h>
using namespace std;

int C;

int n,m;
vector<int>e[100010];
int w[100010];
vector<int>vw;

void dfs(int x,int fa){
    int ret=1;
    for(int i=0;i<e[x].size();++i){
        if(e[x][i]==fa){
            continue;
        }
        dfs(e[x][i],x);
        ret*=w[e[x][i]];
    }
    for(int i=0;i<e[x].size();++i){
        if(e[x][i]!=fa)ret+=w[e[x][i]];
    }
    w[x]=ret;
    vw.push_back(ret);
}

bool cmp(int a,int b){
    return a>b;
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>C;
    cin>>n;
    for(int i=1,u,v;i<n;++i){
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        vw.clear();
        dfs(s,0);
        sort(vw.begin(),vw.end(),cmp);
        if(lower_bound(vw.begin(),vw.end(),w[t],cmp)-vw.begin()+1<=r){
            cout<<1<<"\n";
        }
        else{
            cout<<0<<"\n";
        }
    }
}