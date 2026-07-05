#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,t;
int n,hd[5010],nxt[10020],to[10020],cnt;
int uson[5010],siz[5010],ul[5010],aul[5010],fa[5010];
int dp[5010][5010],ans,dep[5010];
/*
struct fs{
    int up, dw;
};
int ttt(int rd1,int rd2){
    int k=rd1%rd2;
    while(k!=0){
        rd1=rd2;
        rd2=k;
        k=rd1%rd2;
    }
    return rd2;
}
fs add(fs rd1,fs rd2){
    fs re;
    re.up=rd1.up*rd2.dw+rd2.up*rd1.dw;
    re.dw=rd1.dw*rd2.dw;
    int t=ttt(re.up,re.dw);
    re.up/=t,re.dw/=t;
    return re;
}
fs mul(fs rd1,fs rd2){
    fs re;
    re.up=rd1.up*rd2.up;
    re.dw=rd1.dw*rd2.dw;
    return re;
}*/
void mkeg(int u,int v){
    nxt[++cnt]=hd[u];
    hd[u]=cnt;
    to[cnt]=v;
}
int fastpow(int a,int x){
    int re=1;
    while(x){
        if(x&1)re*=a;
        a=a*a;
        a%=mod;re%=mod;
        x>>=1;
    }
    return re;
}
int niw(int ppp){
    return fastpow(ppp,mod-2);
}
void dfs1(int nw,int nfa){
//    cout<<nw<<" "<<nfa<<" in dfs1"<<endl;
    siz[nw]=1;
    for(int i=hd[nw];i;i=nxt[i]){
//            cout<<i<<endl;
        int v=to[i];
        if(v==nfa)continue;
        dfs1(v,nw);
        siz[nw]+=siz[v];
    }
    uson[nw]=0;int sizson=0;
    for(int i=hd[nw];i;i=nxt[i]){
        int v=to[i];
        if(v==nfa)continue;
        if(siz[v]>=sizson){
            uson[nw]=v;

            sizson=siz[v];
        }
    }
}
void dfs2(int nw,int nfa){
//    cout<<nw<<" "<<nfa<<" in dfs2"<<endl;
    if(uson[nw])
        dfs2(uson[nw],nw);
    ul[nw]=ul[uson[nw]]+1;
    aul[nw]=ul[uson[nw]];
    for(int i=hd[nw];i;i=nxt[i]){
        int v=to[i];
        if(v==nfa)continue;
        if(v==uson[nw])continue;
        dfs2(v,nw);
        aul[nw]+=ul[v];
    }
}
void dfs3(int nw,int nfa){
    dep[nw]=dep[nfa]+1;
    for(int i=0;i<dep[nw];i++){
    //    cout<<"check"<<dp[nfa][i]<<" "<<ul[nw]<<" "<<niw(aul[nfa])<<" "<<aul[nfa]<<endl;
        dp[nw][i+1]+=dp[nfa][i]*(aul[nfa]-ul[nw])*niw(aul[nfa])%mod;
        dp[nw][i]+=dp[nfa][i]*ul[nw]*niw(aul[nfa])%mod;
    }
    for(int i=0;i<=dep[nw];i++){
        dp[nw][i]%=mod;
        ans+=dp[nw][i]*i;
    //    cout<<nw<<" "<<i<<" "<<dp[nw][i]<<endl;
        ans%=mod;
    }

   /* dp[nw]=dp[nfa]*ul[nw]*niw(aul[nfa])%mod;
    dp[nw]%=mod;*/
 /*   ans+=dp[nw];
    ans%=mod;*/
    for(int i=hd[nw];i;i=nxt[i]){
        int v=to[i];
        if(v==nfa)continue;
        dfs3(v,nw);
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
 //  cout<<1*niw(6)%mod;
   // cout<<fastpow(69,mod-2)*69%mod;
    cin>>c>>t;
    while(t--){
        memset(hd,0,sizeof(hd));
        memset(nxt,0,sizeof(nxt));
        memset(to,0,sizeof(to));
        memset(uson,0,sizeof(uson));
        memset(siz,0,sizeof(siz));
        memset(ul,0,sizeof(ul));
        memset(aul,0,sizeof(aul));
        memset(fa,0,sizeof(fa));
        memset(dp,0,sizeof(dp));
        memset(dep,0,sizeof(dep));
        cnt=0,ans=0;
        cin>>n;
        int ut,vt;
        for(int i=1;i<n;i++){
            cin>>ut>>vt;
            mkeg(ut,vt);
            mkeg(vt,ut);
            fa[vt]=ut;
        }
        dfs1(1,0);
        dfs2(1,0);
        dp[1][0]=1;
        dfs3(1,0);
/*        queue<int> q;
        q.push(1);
        while(!q.empty()){

            int u=q.front();q.pop();
            cout<<"Now is "<<u<<" uson is "<<uson[u]<<" size is "<<siz[u]<<" ul is "<<ul[u]<<" aul is "<<aul[u]<<endl;
            for(int i=hd[u];i;i=nxt[i]){
                    int v=to[i];
                if(v==fa[u])continue;
                q.push(v);
            }
        }*/
        cout<<ans<<endl;
    }

}
