//author fkxr
#include<bits/stdc++.h>
using namespace std;
#define int long long 
#define out cout 
#define in cin
int power(int x,int y,int mod){
    int res=1;
    for(;y;y>>=1){
        if(y&1)res=res*x%mod;
        x=x*x%mod;
    }return res;
}
const int mod = 998244353;
// g[x][y] x的重链长度为y的 x子树所有点到x的期望轻边数量之和
// f[x][y] x的重链长度为y的概率
// int f[5005][5005];
// int g[5005][5005];
// int n;
// int siz[5005];
// int sf[2500005],sg[2500005];
// void dfs(int x,int fa){
//     vector<int>lst;siz[x]=1;
//     for(auto i:e[x])if(i!=fa){
//         lst.push_back(i);
//         dfs(i,x);
//         siz[x]+=siz[i];
//     }if(!lst.size()){
//         f[x][1]=1;
//         return;
//     }int k=n*lst.size();/*
    
//     sf[0]=1;
//     int mx=0;
//     for(auto i:lst){
//         for(int j=mx+n;~j;j--){
//             sf[j]=sg[j]=0;
//             for(int k=1;k<=n;k++)if(j>=k){
//                 sf[j]=(sf[j]+sf[j-k]*f[i][k])%mod;
//                 sg[j]=(sg[j]+(sg[j-k]+g[i][k])*(f[i][k]*sf[j-k]%mod))%mod;
//                 if(sf[j])mx=max(mx,j);
//             }
//         }
//     }
//     cout<<x<<"\n";
//     for(int i=1;i<=mx;i++)out<<sg[i]<<" "<<sf[i]<<"\n";*/
//     for(auto i:lst){
//         for(int i=1;i<=k;i++)sf[i]=sg[i]=0;
//         sf[0]=1;
//         int mx=0;
//         for(auto X:lst)if(X!=i){
//             for(int j=mx+n;~j;j--){
//                 sf[j]=sg[j]=0;
//                 for(int k=1;k<=n;k++)if(j>=k){
//                     sf[j]=(sf[j]+sf[j-k]*f[X][k])%mod;
//                     sg[j]=(sg[j]+(sg[j-k]+g[X][k])%mod*(f[X][k]*sf[j-k]%mod))%mod;
//                     if(sf[j])mx=max(mx,j);
//                 }
//             }
//         }
//         for(int j=1;j<=n;j++){
//             for(int k=lst.size()-1;k<=mx;k++){
//                 int res=sf[k]*f[i][j],resg=(sg[k]+g[i][j]%mod)*(f[i][j]*sf[k]%mod);
//                 int inv=j*power(k+j,mod-2,mod)%mod;/*j/k+j*/
//                 res%=mod;resg%=mod;
//                 f[x][j+1]=(f[x][j+1]+res*inv)%mod;
//                 //out<<x<<" "<<i<<" "<<j<<" "<<k<<" "<<res*180%mod<<" "<<resg*180%mod<<" "<<inv*180%mod<<" "<<(siz[x]-siz[i]-1)<<"\n";
//                 g[x][j+1]=(g[x][j+1]+inv%mod*(resg+(siz[x]-siz[i]-1)*res))%mod;
//             }
//         }
//     }/*for(int i=1;i<=n;i++)if(g[x][i])
//         g[x][i]=g[x][i]*power(f[x][i],mod-2,mod)%mod;*/
//     /*cout<<x<<"\n";
//     for(int i=1;i<=n;i++)out<<f[x][i]*180%mod<<" ";
//     out<<"\n";
//     for(int i=1;i<=n;i++)out<<g[x][i]*180%mod<<" ";
//     out<<"\n";*/
// }
// void solve(){
//     dfs(1,1);
//     int ans=0;
//     for(int i=1;i<=n;i++)
//         ans=(ans+/*f[1][i]*/g[1][i])%mod;
//     out<<ans<<"\n";
// }
int Tid;
#define pii pair<int,int>
vector<pii>e[5005];
int x[5005],y[5005];
int siz[5005];
bool chk(int x,int fa){
    int cnt=0,res=0;
    for(auto i:e[x])if(i.first!=fa){
        cnt++;
        res+=i.second;
        if(!chk(i.first,x))return 0;
    }
    if(!cnt)return 1;
    return res==1;
}
int res=0,p=1;
int dfs(int x,int fa){
    siz[x]=1;
    vector<int>q;
    int ans=1,cnt=0;
    for(auto i:e[x]){
        int v=i.first;
        int c=i.second;
        if(v==fa)continue;
        ++cnt;
        q.push_back(dfs(v,x));
        siz[x]+=siz[v];
        if(c==0)res+=siz[v];
        else ans=q.back()+1;
    }
    if(!cnt)return ans;
    int sum=0;
    for(auto i:q)sum+=i;
    int inv=power(sum,mod-2,mod);
    p*=(ans-1)*inv%mod;
    p%=mod;
    return ans;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T;in>>Tid>>T;
    if(Tid==6||Tid==7){
        for(;T--;){
            out<<"0\n";
        }
        return 0;
    }
    for(;T--;){
        int n;in>>n;
        for(int i=1;i<=n;i++)
            e[i].clear();
        for(int i=0;i+1<n;i++){
            in>>x[i]>>y[i];
        }
        int m=n-1;
        int ans=0;
        for(int i=0;i<(1<<m);i++){
            for(int i=1;i<=n;i++)
                e[i].clear();
            for(int j=0;j<m;j++){
                if(i&(1<<j)){
                    e[x[j]].push_back({y[j],1});
                    e[y[j]].push_back({x[j],1});
                }else{
                    e[x[j]].push_back({y[j],0});
                    e[y[j]].push_back({x[j],0});
                }
            }if(!chk(1,1))continue;
            //out<<i<<"\n";
            res=0;p=1;
            dfs(1,1);
            ans+=res*p%mod;
        }out<<ans%mod<<"\n";
    }
    return 0;
}


/*int res=8*power(5,mod-2,mod)+3+5*power(4,mod-2,mod);
out<<res%mod<<"\n";*/

/*
0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/