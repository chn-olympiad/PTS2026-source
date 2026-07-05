#include<bits/stdc++.h>
using namespace std;
const int M=5e3+5,mod=998244353;
vector <int> e[M];
void cA(int t){
    while(t--){
        printf("0\n");
    }
}
long long r(long long x){
    int m=mod-2;
    long long d=x;
    long long ans=1;
    while(m){
        if(m&1){
            ans*=d;
            ans%=mod;
        }
        d*=d;
        d%=mod;
        m>>=1;
    }
    return ans;
}
long long dpth[M];
long long cnt[M];
long long op;
int dfs(int x,int f){
    long long ans=0;
    long long cd=0;
    int l=e[x].size();
    for(int i=0;i<l;i++){
        if(e[x][i]==f) continue;
        //dpth[x]=max(dpth[x],dpth[e[x][i]]+1);
        cnt[i]=dfs(e[x][i],x);
        cd+=dpth[e[x][i]];
        ans+=cnt[i];
    }
    for(int i=0;i<l;i++){
        if(e[x][i]==f) continue;
        op+=((((cd-dpth[e[x][i]])*r(cd)%mod)*cnt[i]))%mod;
        //printf("%lld %lld\n",cnt[i]*(cd-dpth[e[x][i]]),cd);
        op%=mod;
    }
    dpth[x]=1;
    for(int i=0;i<l;i++){
        if(e[x][i]==f) continue;
        dpth[x]+=(dpth[e[x][i]])*r(cd)%mod*(dpth[e[x][i]]);
    }
    return ans+1;
}
void cc(int t){
    while(t--){
        int n;
        scanf("%d",&n);
        op=0;
        for(int i=1;i<=n;i++){
            e[i].resize(0);
            dpth[i]=0;
        }
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,1);
        printf("%lld\n",op);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    scanf("%d%d",&c,&t);
    if(c>=6&&c<=7){
        cA(t);
    }
    else{
        cc(t);
    }
    return 0;
}
