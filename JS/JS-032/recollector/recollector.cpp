#include <bits/stdc++.h>
using namespace std;
const int mod=998244353;
struct mint{
    int x;
    mint(){x=0;}
    mint(int a){
        x=a;
        if(a<0)a+=mod;
        if(a>mod)a-=mod;
    }
    mint(long long a){
        a%=mod;
        if(a<0)a+=mod;
    }
    friend inline mint operator+(mint a,mint b){
        a.x+=b.x;
        if(a.x>=mod)a.x-=mod;
        return a;
    }
    friend inline mint operator-(mint a,mint b){
        a.x-=b.x;
        if(a.x<0)a.x+=mod;
        return a;
    }
    friend inline mint operator*(mint a,mint b){
        a.x=1ll*a.x*b.x%mod;
        return a;
    }
    friend inline mint qpow(mint a,int b){
        mint ans=1;
        while(b){
            if(b&1)ans=ans*a;
            a=a*a;
            b>>=1;
        }
        return ans;
    }
    friend inline mint inv(mint x){
        return qpow(x,mod-2);
    }
    friend inline mint operator/(mint a,mint b){
        a=a*inv(b);
        return a;
    }
};
mint dp[5005][5005];
mint invdp[5005],ans[5005];
int dep[5005],mxd[5005],son[5005],sz[5005];
vector<int>g[5005];
mint h[5005],s[5005],INV[5005],t[5005],q[5005];
void dfs(int u,int f){
    int num=g[u].size()-(f!=0);
    sz[u]=mxd[u]=1;
    if(num==0){
        dp[u][1]=1;
        invdp[u]=1;
        return ;
    }
    for(int v:g[u]){
        if(v==f)continue;
        dep[v]=dep[u]+1;
        dfs(v,u);
        sz[u]+=sz[v];
        if(sz[v]>sz[son[u]]){
            son[u]=v;
        }
        mxd[u]=max(mxd[u],mxd[v]+1);
    }
    memset(h,0,sizeof(h));
    memset(s,0,sizeof(s));
    h[0]=1;
    s[0]=1;
    int H=0,S=0;
    for(int v:g[u]){
        if(v==f)continue;
        for(int i=H;i>=0;i--){
            for(int j=1;j<=mxd[v];j++){
                h[i+j]=h[i+j]+h[i]*dp[v][j];
            }
            h[i]=0;
        }
        H+=mxd[v];
        if(v==son[u])continue;
        for(int i=S;i>=0;i--){
            for(int j=1;j<=mxd[v];j++){
                s[i+j]=s[i+j]+s[i]*dp[v][j];
            }
            s[i]=0;
        }
        S+=mxd[v];
    }
    for(int v:g[u]){
        if(v==f)continue;
        if(v==son[u]){
            for(int vl=1;vl<=mxd[v];vl++){
                for(int len=0;len<=S;len++){
                    ans[v]=ans[v]+vl*INV[vl+len]*dp[v][vl]*s[len];
                    dp[u][vl+1]=dp[u][vl+1]+vl*INV[vl+len]*dp[v][vl]*s[len];
                }
            }
        }else{
            for(int i=0;i<=H;i++)t[i]=h[i];
            for(int val=H;val>=mxd[v];val--){
                q[val-mxd[v]]=t[val]*invdp[v];
                for(int i=1;i<=mxd[v];i++){
                    t[val-mxd[v]+i]=t[val-mxd[v]+i]-q[val-mxd[v]]*dp[v][i];
                }
            }
            int num=H-mxd[v];
            for(int vl=1;vl<=mxd[v];vl++){
                for(int len=0;len<=num;len++){
                    ans[v]=ans[v]+vl*INV[vl+len]*dp[v][vl]*q[len];
                    dp[u][vl+1]=dp[u][vl+1]+vl*INV[vl+len]*dp[v][vl]*q[len];
                }
            }
        }
    }
    invdp[u]=mint(1)/dp[u][mxd[u]];
}
void dfs2(int u,int f){
    for(int v:g[u]){
        if(v==f)continue;
        ans[v]=ans[v]+ans[u];
        dfs2(v,u);
    }
}
void solve(){
    memset(sz,0,sizeof(sz));
    memset(son,0,sizeof(son));
    memset(ans,0,sizeof(ans));
    memset(dp,0,sizeof(dp));
    memset(invdp,0,sizeof(invdp));
    memset(dep,0,sizeof(dep));
    memset(mxd,0,sizeof(mxd));
    int n;
    cin>>n;
    for(int i=1;i<=n;i++){
        g[i].clear();
    }
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    dfs2(1,0);
    mint res=0;
    for(int i=1;i<=n;i++){
        res=res+dep[i]-ans[i];
    }
    cout<<res.x<<'\n';
    return ;
}
int main(){
    for(int i=1;i<=5000;i++)INV[i]=mint(1)/i;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        solve();
    }
}
/*
first let's think of a dp, let dp_i,j be the probobility that the length of the heavy chain of i is now j,and during the transform,we can try to optimize it
by realizing that it is a backpack on tree,we only care about the total length of the son chain,so during solving a subtree we can try to make another dp
that is let f_j be the probobility to make the sum length of the chain be j,and that is O(sz[u]sz[v]),which is O(n^2),and finally if we count the sum length
which is O(sz) and count a subtree and its depth then the transform is O(sz^2),let's think of the complexcity of backpack erasing,which is O(sz[u]sz[v]),
but it's not correct because the final sz[u] is too large but if the complexcity is (sz[v])(sz[u]-sz[v]),then lets think of a pair of point,they would be
calculated only on LCA and a subtree,so thar remind us if sz[u]-sz[v] is greater than sz[v],the complexcity is correct,so the only problem is to calculate
the answer for the heavy son,and then it become easy to calculate if we only care about the answer of the light son,so then the transfer is easy to be done
and another problem is that how to calculate the answer,because of the linear propoties of the expect value,it can be calculated by the depth substract each
edge:the possibility that it is a heave edge,and then we need to calculate that,then when solving a vertex then the possibility can be added so the total 
complexcity if O(n^2),but there're another problem,the work of deleting an item during the backpack isn't easy,we need to know the inv of each number,
which is not easy,but actually we only need to know the inverse of dp_u,mxd[u],where there's only O(n) inv need to be solved,having no effect on complexcity 
*/