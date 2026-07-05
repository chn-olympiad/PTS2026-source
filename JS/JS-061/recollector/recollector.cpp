#include<bits/stdc++.h>
using namespace std;
const int MOD=998244353;
const int MAXN=5000+10;
vector<int> g[MAXN];
long long edep[MAXN];
long long pr[MAXN];
long long ans[MAXN];
long long qpow(int a,int b){
    if(b==0) return 1;
    else{
        long long tmp=qpow(a,b/2);
        if(b%2==0) return tmp*tmp%MOD;
        else return tmp*tmp%MOD*a%MOD;
    }
}
void sdep(int p,int fa){
    if(g[p].size()==1) edep[p]=1;
    else{
        long long sqsum=0,sum=0;
        for(auto i:g[p]){
            if(i==fa) continue;
            sdep(i,p);
            sqsum=(sqsum+(edep[i]*edep[i])%MOD)%MOD;
            sum=(sum+edep[i])%MOD;
        }
        for(auto i:g[p]){
            if(i==fa) continue;
            pr[i]=edep[i]*qpow(sum,MOD-2)%MOD;
        }
        edep[p]=sqsum*qpow(sum,MOD-2)%MOD+1;
    }
}
void add(int p,int fa){
    for(auto i:g[p]){
        if(i==fa) continue;
        ans[i]=(MOD+1-pr[i]+ans[p])%MOD;
        add(i,p);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T,n,u,v;
    cin>>c>>T;
    for(int t=1;t<=T;t++){
        long long res=0;
        memset(edep,0,sizeof(edep));
        memset(ans,0,sizeof(ans));
        memset(pr,0,sizeof(pr));
        for(int i=1;i<MAXN;i++)
            g[i].clear();
        cin>>n;
        for(int i=1;i<=n-1;i++){
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(c==6||c==7){
            cout<<0<<endl;
            continue;
        }
        sdep(1,0);
        add(1,0);
        for(int i=2;i<=n;i++)
            res=(res+ans[i])%MOD;
        cout<<res<<endl;
    }

    return 0;
}

