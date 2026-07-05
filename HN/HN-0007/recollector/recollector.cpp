#include<bits/stdc++.h>
// #define int long long
using namespace std;
const int P=998244353;
int power(int x,int y=P-2){
   if(!y)return 1;
   int tmp=power(x,y>>1);
   if(y&1)return 1ll*tmp*tmp%P*x%P;
   return 1ll*tmp*tmp%P;
}
int testid,T;
int n;
int inv[5005];
vector<int> ljb[5005];
vector<int> dp[5005];//dp[i][j][k]表示链长为j，总和为k的期望，
vector<int> g[5005];//dp[i][j][k]表示链长为j，总和为k的期望，
int f[5005][5005];//f[i][j]表示点i，链长为j，期望
int h[5005],hg[5005];
int mdep[5005];
int siz[5005];
vector<int> D[5005];
int ans;
void getf(int cur,int fa){
   siz[cur]=1;
   for(int v:ljb[cur]){
      if(v==fa)continue;
      getf(v,cur);
      siz[cur]+=siz[v];
   }
   mdep[cur]=1;
   bool flg=false;
   for(int v:ljb[cur]){
      if(v==fa)continue;
      flg=true;
      mdep[cur]=max(mdep[v]+1,mdep[cur]);
      for(int s:D[v])D[cur].push_back(s);
   }
   sort(D[cur].begin(),D[cur].end());
   vector<int> E;
   for(int i=0;i<D[cur].size();i++){
      if(!i||D[cur][i]^D[cur][i-1])E.push_back(D[cur][i]);
   }
   D[cur]=E;
   // printf("%lu %d\n",D[cur].size(),mdep[cur]);
   // cerr<<mdep[cur]<<'\n';
   if(!flg){//
      D[cur].push_back(1);
      f[cur][1]=1;
      return;
   }
   // printf("%lu\n",D[cur].size());
   // printf("cur=%d\n",cur);
   // for(int v:D[cur])printf("%d ",v);
   // puts("");
   // puts("");
   // for(int v:ljb[cur]){
   //    if(v==fa)continue;
   //    for(int j=1;j<=mdep[v];j++){//我认为(cur,v)是重边，考虑枚举
   //       ;
   //    }
   // }
   int md=0;
   dp[0].push_back(1);//链长未钦定，总和为0，期望为1
   g[0].push_back(1);
   for(int v:ljb[cur]){
      if(v==fa)continue;
      // printf("v=%d\n",v);
      for(int i:D[cur]){//枚举可能链长
         int lim=dp[i].size()+mdep[v];
         for(int k=0;k<lim;k++)h[k]=0,hg[k]=0;
         for(int j:D[v]){//枚举v的链长
            for(int k=0;k<dp[i].size();k++){
               // printf("i=%d j=%d k=%d %d*%d\n",i,j,k,dp[i][k],f[v][j]);
               h[j+k]+=1ll*dp[i][k]*f[v][j]%P;
               if(h[j+k]>=P)h[j+k]-=P;
               hg[j+k]+=1ll*g[i][k]*f[v][j]%P;
               if(hg[j+k]>=P)hg[j+k]-=P;
            }
         }
         for(int k=0;k<lim;k++){
            if(k<dp[i].size())dp[i][k]=h[k];
            else dp[i].push_back(h[k]);
            if(k<g[i].size())g[i][k]=hg[k];
            else g[i].push_back(hg[k]);
         }
      }
      int lim=dp[0].size()+mdep[v];
      for(int k=0;k<lim;k++)h[k]=0,hg[k]=0;
      for(int j:D[v]){//枚举v的链长
         for(int k=0;k<dp[0].size();k++){//枚举大小
            // printf("j=%d k=%d f=%d\n",j,k,f[v][j]);
            while(dp[j].size()<=j+k)dp[j].push_back(0),g[j].push_back(0);
            // printf("j=%d K=%d %d %d\n",j,j+k,dp[0][k],f[v][j]);
            dp[j][j+k]+=1ll*dp[0][k]*f[v][j]%P;
            if(dp[j][j+k]>=P)dp[j][j+k]-=P;//
            g[j][j+k]+=1ll*g[0][k]*f[v][j]%P*siz[v]%P;
            if(g[j][j+k]>=P)g[j][j+k]-=P;//
            h[j+k]+=1ll*dp[0][k]*f[v][j]%P;
            if(h[j+k]>=P)h[j+k]-=P;
            hg[j+k]+=1ll*g[0][k]*f[v][j]%P;
            if(hg[j+k]>=P)hg[j+k]-=P;
         }
      }
      for(int k=0;k<lim;k++){
         if(k<dp[0].size())dp[0][k]=h[k];
         else dp[0].push_back(h[k]);
         if(k<g[0].size())g[0][k]=hg[k];
         else g[0].push_back(hg[k]);
      }
      md=max(md,mdep[v]);
      //考虑对于0进行转移
   }
   for(int i:D[cur]){
      for(int j=i;j<dp[i].size();j++){
         // printf("cur=%d i=%d j=%d dp=%d g=%d\n",cur,i,j,dp[i][j],g[i][j]);
         int v=dp[i][j];
         f[cur][i+1]+=1ll*v*i%P*inv[j]%P;
         if(f[cur][i+1]>=P)f[cur][i+1]-=P;
         ans+=1ll*g[i][j]*(j-i)%P*inv[(j)]%P;//带了siz[v]的版本
         if(ans>=P)ans-=P;
      }
      dp[i].clear();
      g[i].clear();
   }
   dp[0].clear(),g[0].clear();
   for(int &v:D[cur])v++;
   // printf("ans=%d\n",ans);
   // printf("cur=%d\n",cur);
   // for(int i=1;i<=mdep[cur];i++){
   //    printf("%d ",f[cur][i]);
   // }
   // puts("");
   // int all=0;
   // g1[cur][0]=1,g2[cur][0]=1;
   // for(int v:ljb[cur]){
   //    if(v==fa)continue;
   //    for(int i=0;i<=all+mdep[cur];i++){
   //       h[i]=0;
   //    }
   //    for(int i=0;i<=all;i++){
   //       for(int j=1;j<=mdep[cur];j++){
   //          h[i+j]+=1ll*g[i]*dp[v][j];
   //       }
   //    }
   // }
   return;
}
void solve(){
   scanf("%d",&n);
   for(int i=1;i<=n;i++)ljb[i].clear(),D[i].clear();
   for(int i=1;i<=n;i++){
      dp[i].clear(),g[i].clear();
      for(int j=0;j<=n;j++){
         f[i][j]=0;
      }
   }
   ans=0;
   for(int i=1;i<n;i++){
      int u,v;
      scanf("%d%d",&u,&v);
      ljb[u].push_back(v);
      ljb[v].push_back(u);
   }
   getf(1,0);
   printf("%d\n",ans);
   // exit(0);
   return;
}
int main(){
   freopen("recollector.in","r",stdin);
   freopen("recollector.out","w",stdout);
   // freopen("recllector.")
   for(int i=1;i<=5000;i++)inv[i]=power(i);
   scanf("%d%d",&testid,&T);
   while(T--)solve();
   return 0;
}