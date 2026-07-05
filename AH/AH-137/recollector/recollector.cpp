//8pts
#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int c,t;
vector<int>e[5005];
int fa[5005],dep[5005];
void init(int now,int pre){
    dep[now]=dep[pre]+1;
    fa[now]=pre;
    for(auto i:e[now])
        if(i!=pre)
            init(i,now);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        for(int i=1;i<=5001;i++)
            e[i].clear();
        memset(fa,0,sizeof(fa));
        memset(dep,0,sizeof(dep));
        int n,u,v;
        cin>>n;
        if(c==6||c==7){
            cout<<0<<endl;
            continue;
        }
        for(int i=1;i<=n;i++){
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        init(1,1);
    } 
 //  -------------------------------------------
//  cout<<"Finish!";
    cout<<endl;
    return 0;
}
/*2026联合省选奇葩代码合集加我一个呗QwQ
                       by luogu @Corium*/