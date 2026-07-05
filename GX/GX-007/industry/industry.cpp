#include<bits/stdc++.h>
using namespace std;
const int N=2e4+4;

void pre(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
}

int f[N][N];
int c,n,m;

int hd[N],nxt[N],to[N],top;
void add(int u,int v){
    ++top;
    nxt[top]=hd[u];
    hd[u]=top;
    to[top]=v;
}

int cnt[N],sum;
int sz[N];
void predo(){
    top=0;
    for(int i=1;i<N;i++){
        if(!cnt[i]) break;
        cnt[i]=0;
    }
}

void dp(int now,int fa,int root){
    sz[now]=1;
    f[root][now]=1;
    for(int i=hd[now]; i; i=nxt[i]){
        int p=to[i];
        if(p==fa) continue;
        dp(p,now,root);
        f[root][now]=max(f[root][now],f[root][p]+1);
        sz[now]+=sz[p];
    }
    cnt[f[root][now]]++;
}
void dp2(int now,int fa,int root){
    for(int i=hd[now]; i; i=nxt[i]){
        int p=to[i];
        if(p==fa) continue;
        dp2(p,now,root);
        f[root][now]=cnt[f[root][now]]+1;
    }
}

int ask(int s,int t,int r){
    return f[s][t]<=r;
}

void init(){
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        add(u,v); add(v,u);
    }

    for(int i=1;i<=n;i++){
        predo();
        dp(i,0,i);
        for(int i=2;i<N;i++){
            if(!cnt[i]) break;
            cnt[i]+=cnt[i-1];
        }
        dp2(i,0,i);
    }

}

int main(){
    pre(); init();


    while(m--){
        int s,t,o1,o2,r;
        cin>>s>>t>>o1>>o2>>r;
        cout<<ask(s,t,r)<<endl;
    }
    return 0;
}
