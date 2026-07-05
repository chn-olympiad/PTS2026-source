#include<bits/stdc++.h>
using namespace std;
int testid;
int n,K;
string S,T;
bool all=false;
int calc(string S,string T){
   int tmp=0;
   bool flg=false;
   for(int i=0;i<T.size();i++){
      string need="";
      for(int j=i;j<T.size();j++){
         need+=T[j];
         if(need<S)tmp++;
         if(need==S)flg=true;
      }
   }
   if(!flg)tmp=0;
   // if(T=="001001001"){
   //    printf("tmp=%d\n",tmp);
   // }
   return tmp;
}
void dfs(int cur,int len){
   if(cur>len){
      if(calc(S,T)==K){
         cout<<T<<'\n';
         all=true;
      }
      return;
   }
   T.push_back('1');dfs(cur+1,len);T.pop_back();
   T.push_back('0');dfs(cur+1,len);T.pop_back();
   return;
}
vector<string> neta;
bool vis[205];
int dp[3005],pre[3005];

int f[205][3005];
int P[205][3005];
void solve(){
   scanf("%d%d",&n,&K);
   cin>>S;
   if(S=="0"){
      puts("Impossible");
      return;
   }
   bool flg=false;
   for(int i=0;i<S.size();i++){
      if(S[i]=='1')flg=true;
   }
   if(!flg){
      //考虑加入一个0上升n-1，加入一个1不变，然后重置计数器，感觉上贪一下不劣？不见得
      //我们要求出一个最优的序列 A，最小化
      int ans=2e9;
      string lst="";
      string need=S;
      int cnt=n*(n+1)/2-1;
      while(cnt<K){
         // printf("cnt=%d\n",cnt);
         int lim=K-cnt;
         for(int j=0;j<=lim;j++)dp[j]=1e9,pre[j]=0;
         dp[0]=0;
         for(int k=1;k<n;k++){//枚举长度
            int weight=(k*(k+1)/2);
            for(int j=weight;j<=lim;j++){
               if(dp[j-weight]+(j+1)<dp[j]){
                  pre[j]=k;
                  dp[j]=min(dp[j-weight]+(j+1),dp[j]);
               }
            }
         }
         string neta=need;
         int now=lim;
         while(now){
            neta+='1';
            for(int j=1;j<=pre[now];j++)neta+='0';
            now-=pre[now]*(pre[now]+1)/2;
         }
         if(neta.size()<ans)lst=neta,ans=neta.size();
         need+='0';
         cnt+=(n-1);
         // cout<<need<<'\n';
         if(cnt==K){
            cout<<need<<'\n';
            return;
         }
      }
      if(!lst.size()){
         puts("Impossible");
         return;
      }
      cout<<lst<<'\n';
      return;
   }
   all=false;
   int cnt=0;
   int delta=0;
   vector<int> id;
   for(int i=0;i<S.size();i++){
      string T="";
      int flg=0;
      for(int j=i;j<S.size();j++){
         T+=S[j];
         if(!flg){
            if(S[j]<S[j-i])flg=-1;
            if(S[j]>S[j-i])flg=1;
         }
         if(T<S)cnt++;
      }
      if(flg==-1)delta++;
      if(!flg){
         id.push_back(i);
      }
   }
   // cout<<cnt<<'\n';
   if(cnt>K){
      puts("Impossible");
      return;
   }
   int len=S.size();
   string mid=S;
   int ans=1e9;
   string lst="";
   if(S.size()<=50){
      for(int i=0;i<neta.size();i++){
         string tmp=neta[i]+S;
         if(calc(S,tmp)==K){
            if(tmp.size()<ans)ans=tmp.size(),lst=tmp;
         }
      }
   }
   // printf("cnt=%d\n",cnt);
   int meta=0;
   for(int i=0;i<S.size();i++){
      if(S[i]=='1')break;
      meta++;
   }
   while(cnt<=K){
      // if(mid=="1100"){
      //    puts("11");
      // }
   //往前面加入一个0，考虑把字符串往里加，然后用O(n)做一次
   //考虑可以在前面做一个类似背包的东西？
      // printf("cnt=%d\n",cnt);
      // printf("calc=%d\n",calc(S,mid));
      // cout<<mid<<'\n';
      // cout<<cnt<<'\n';
      // for(int k=0;k<neta.size();k++){
      for(int i=0;i<neta.size();i++){//把neta[i]放在后面，
         string less=mid+neta[i];
         if(less.size()>=ans)continue;
         // if(calc(S,less)==K){
         //    if(less.size()<ans)ans=less.size(),lst=less;
         // }
         // continue;
         int chk=cnt+(delta)*neta[i].size();
         for(int I=0;I<neta[i].size();I++){
            string cow="";
            for(int J=I;J<neta[i].size();J++){
               cow+=neta[i][J];
               if(cow<S)chk++;
            }
         }
         for(int st:id){
            // printf("st=%d\n",st);
            for(int j=0;j<neta[i].size();j++){
               if(j>=st)break;
               if(neta[i][j]==S[S.size()-st+j]){
                  if(j==st-1)continue;
                  chk++;
                  continue;
               }
               if(neta[i][j]>S[S.size()-st+j]){
                  break;
               }
               if(neta[i][j]<S[S.size()-st+j]){
                  chk+=neta[i].size()-j;
                  break;
               }
            }
         }
         if(chk==K){
            // if(less=="0000000000000000111111111111111111111111110000010"){
            
            // printf("calc=%d\n",calc(S,less));
            // printf("delta=%d\n",delta);
            // printf("chk=%d\n",chk);
            // printf("cnt=%d\n",cnt);
            // }
            if(less.size()<ans){
               ans=less.size();
               lst=less;
            }
            continue;
         }
         if(chk>K)continue;
         // if(less=="1100"){
         //    printf("chk=%d %d\n",chk,cnt);
         // }
         if(meta<=1)continue;
         int delta=K-chk;
         int lim=meta;//最多meta-1个0
         // if(less=="1100"){
         //    puts("chk");
         //    printf("%d\n",chk);
         //    printf("%d\n",f[lim][delta]);
         //    printf("lim=%d\n",lim);
         //    printf("delta=%d\n",delta);
         //    // printf("%d\n",f[3][3]);
         // }
         if(f[lim][delta]==2e9)continue;
         // printf("%")
         string add="";
         int now=delta;
         if(f[lim][delta]+less.size()>=ans)continue;
         // printf("now=%d\n",now);
            // if(now<0)exit(0);
         while(now){
            add+='1';
            for(int j=1;j<=P[lim][now];j++)add+='0';
            now-=P[lim][now]*(P[lim][now]+1)/2;
            // printf("now=%d\n",now);
         }
         int st=0,ed=add.size()-1;
         while(st<ed)swap(add[st++],add[ed--]);
         add+=less;
         if(add.size()<ans){
            ans=add.size();
            lst=add;
         }
      }
      // }
      len++;
      cnt+=len;
      mid='0'+mid;
      delta++;
      if(cnt>K)break;
      if(cnt==K){
         cout<<mid<<'\n';
         return;
      }
   }
   if(!lst.size()){
      puts("Impossible");
      return;
   }
   cout<<lst<<'\n';
   // exit(0);
   // for(int len=1;len<=15;len++){
   //    dfs(1,len);
   //    if(all)break;
   // }
   // puts("");
   return;
}
void getneta(int cur,int len){
   if(cur>len){
      neta.push_back(T);
      return;
   }
   T.push_back('1');getneta(cur+1,len);T.pop_back();
   T.push_back('0');getneta(cur+1,len);T.pop_back();
}
void init(){
   neta.push_back("");
   for(int len=1;len<=12;len++){
      getneta(1,len);
   }
   for(int i=1;i<=200;i++){
      for(int j=1;j<=3000;j++)f[i][j]=2e9;
      for(int k=1;k<i;k++){
         int weight=(k*(k+1)/2);
         // if(k==2){
         //    printf("weight=%d\n",weight);
         // }
         for(int j=weight;j<=3000;j++){
            if(f[i][j-weight]+(k+1)<f[i][j]){
               P[i][j]=k;
               f[i][j]=min(f[i][j-weight]+(k+1),f[i][j]);
            }
         }
      }
   }
   return;
}
int main(){
   freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
   init();
   int T;
   scanf("%d%d",&testid,&T);
   while(T--)solve();
   return 0;
}
/*
考虑在前面加入若干个0，然后在后面塞一个01串来满足条件。

其实感觉上后面这个串不会很长？
*/