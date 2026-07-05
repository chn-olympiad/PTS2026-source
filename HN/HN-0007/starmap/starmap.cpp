#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
   return;
}
std::vector<int> ljb[505];
bool mp[505][505];
int cnt[505];
std::vector<std::vector<int> > U;
bool check3(int n){
   for(int i=1;i<=n;i++)if(cnt[i]<=n-3)return true;
   return false;
}
int gettall(int n){
   while(check3(n)){
      for(int i=1;i<=n;i++){
         if(cnt[i]<=n-3){
            int A=0,B=0;
            for(int j=1;j<=n;j++){
               if(i==j)continue;
               if(!mp[i][j]){
                  if(!A)A=j;
                  else if(!B)B=j;
                  else break;
               }
            }
            std::vector<int> upd;
            upd.push_back(A);
            upd.push_back(B);
            upd.push_back(i);
            for(int i=0;i<upd.size();i++){
               for(int j=0;j<upd.size();j++){
                  if(i==j)continue;
                  mp[upd[i]][upd[j]]=!mp[upd[i]][upd[j]];
                  if(!mp[upd[i]][upd[j]])cnt[upd[i]]--;
                  else cnt[upd[i]]++;
               }
            }
         }
      }
   }
   int all=0;
   for(int i=1;i<=n;i++){
      for(int j=i+1;j<=n;j++){
         all+=mp[i][j];
      }
   }
   return all;
}
void solvek3(int n){
   while(check3(n)){
      for(int i=1;i<=n;i++){
         if(cnt[i]<=n-3){
            int A=0,B=0;
            for(int j=1;j<=n;j++){
               if(i==j)continue;
               if(!mp[i][j]){
                  if(!A)A=j;
                  else if(!B)B=j;
                  else break;
               }
            }
            std::vector<int> upd;
            upd.push_back(A);
            upd.push_back(B);
            upd.push_back(i);
            U.push_back(upd);
            for(int i=0;i<upd.size();i++){
               for(int j=0;j<upd.size();j++){
                  if(i==j)continue;
                  mp[upd[i]][upd[j]]=!mp[upd[i]][upd[j]];
                  if(!mp[upd[i]][upd[j]])cnt[upd[i]]--;
                  else cnt[upd[i]]++;
               }
            }
         }
      }
   }
   return;
}
bool cmp(pair<int,int> A,pair<int,int> B){
   return A>B;
}
void upd(int n,int S){
   for(int i=1;i<=n;i++){
      if((S>>i-1)&1){
         for(int j=i+1;j<=n;j++){
            if((S>>j-1)&1){
               mp[i][j]=mp[j][i]=!mp[i][j];
            }
         }
      }
   }
   vector<int> u;
   for(int i=1;i<=n;i++){
      if((S>>i-1)&1)u.push_back(i);
   }
   U.push_back(u);
   return;
}
int getall(int n){
   int all=0;
   for(int i=1;i<=n;i++){
      for(int j=i+1;j<=n;j++){
         all+=mp[i][j];
      }
   }
   return all;
}
bool checkk(int n,int k){
   for(int S=0;S<(1<<n);S++){
      if(__builtin_popcount(S)^(k-1))continue;
      vector<pair<int,int> > D;
      for(int i=1;i<=n;i++){
         if((S>>i-1)&1)continue;
         int cnt=0;
         for(int j=1;j<=n;j++){
            if((S>>j-1)&1){
               if(mp[i][j])cnt--;
               else cnt++;
            }
         }
         D.push_back(make_pair(cnt,i));
      }
      sort(D.begin(),D.end(),cmp);
      if(D[0].first+D[1].first<=0)continue;
      // printf("delta=%d\n",D[0].first+D[1].first);
      // printf("%d\n",getall(n));
      upd(n,S|(1<<D[0].second-1));
      upd(n,S|(1<<D[1].second-1));
      // printf("%d\n",getall(n));
      return true;
   }
   for(int S=0;S<(1<<n);S++){
      if(__builtin_popcount(S)^(k-2))continue;
      // vector<pair<int,int> > D;
      // for(int i=1;i<=n;i++){
      //    if((S>>i-1)&1)continue;
      //    int cnt=0;
      //    for(int j=1;j<=n;j++){
      //       if((S>>j-1)&1){
      //          if(mp[i][j])cnt--;
      //          else cnt++;
      //       }
      //    }
      //    D.push_back(make_pair(cnt,i));
      // }
      // sort(D.begin(),D.end(),cmp);
      // if(D[0].first+D[1].first<=0)continue;
      // upd(n,S|(1<<D[0].second-1));
      // upd(n,S|(1<<D[1].second-1));
      vector<int> D;
      for(int i=1;i<=n;i++){
         
      }
      /*

      */
      // if(val<=0)continue;
      // M.push_back(make_pair(val,S));
      // upd(n,S);
      // // printf("S=%d val=%d\n",S,val);
      // return true;
   }
   vector<pair<int,int> > M;
   for(int S=0;S<(1<<n);S++){
      if(__builtin_popcount(S)^(k))continue;
      // vector<pair<int,int> > D;
      // for(int i=1;i<=n;i++){
      //    if((S>>i-1)&1)continue;
      //    int cnt=0;
      //    for(int j=1;j<=n;j++){
      //       if((S>>j-1)&1){
      //          if(mp[i][j])cnt--;
      //          else cnt++;
      //       }
      //    }
      //    D.push_back(make_pair(cnt,i));
      // }
      // sort(D.begin(),D.end(),cmp);
      // if(D[0].first+D[1].first<=0)continue;
      // upd(n,S|(1<<D[0].second-1));
      // upd(n,S|(1<<D[1].second-1));
      int val=0;
      for(int i=1;i<=n;i++){
         if((S>>i-1)&1){
            for(int j=i+1;j<=n;j++){
               if((S>>j-1)&1){
                  if(mp[i][j])val--;
                  else val++;
               }
            }
         }
      }
      if(val<=0)continue;
      M.push_back(make_pair(val,S));
      // upd(n,S);
      // // printf("S=%d val=%d\n",S,val);
      // return true;
   }
   if(!M.size())return false;
   sort(M.begin(),M.end());
   upd(n,M[M.size()-1].second);
   return true;
}
int A[1000];
void insert(int m,int x){
   for(int i=m-1;i>=0;i--){
      if((x>>i)&1){
         if(A[i]){
            x^=A[i];
         }
         else{
            A[i]=x;
            return;
         }
      }
   }
   return;
}
void solvek(int n,int k){
   while(checkk(n,k));
   // int m=n*(n-1)/2;
   // for(int i=0;i<m;i++)A[i]=0;
   // for(int S=0;S<(1<<n);S++){
   //    if((__builtin_popcount(S)^k))continue;
   //    int tst=0;
   //    int now=0;
   //    for(int i=1;i<=n;i++){
   //       for(int j=i+1;j<=n;j++){
   //          if((S>>i-1)&1){
   //             if((S>>j-1)&1){
   //                tst|=(1<<now);
   //             }
   //          }
   //          now++;
   //       }
   //    }
   //    insert(m,tst);
   // }
   // int need=0;
   // int now=0;
   // for(int i=1;i<=n;i++){
   //    for(int j=i+1;j<=n;j++){
   //       if(mp[i][j])need|=(1<<now);
   //       now++;
   //    }
   // }
   // for(int S=0;S<(1<<m);S++){
   //    for(int i=0;i<m;i++){
   //       ;
   //    }
   // }
   // printf("%lu\n",need.count());
   return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
   std::vector<int> v) {
   U.clear();
   for(int i=1;i<=n;i++){
      for(int j=1;j<=n;j++){
         mp[i][j]=false;
      }
      cnt[i]=0;
   }
   for(int i=0;i<m;i++){
      mp[u[i]][v[i]]=mp[v[i]][u[i]]=true;
      cnt[u[i]]++,cnt[v[i]]++;
   }
   if(k==3)solvek3(n);
   else{
      solvek(n,k);
   }
   int all=0;
   for(int i=1;i<=n;i++){
      for(int j=i+1;j<=n;j++){
         all+=mp[i][j];
         // if(!mp[i][j]){
         //    printf("%d %d\n",i,j);
         // }
      }
   }
   // int all=gettall(n);
   report(all);
   if(U.size()<=p)
   for(int i=0;i<U.size();i++)invert(U[i]);
   // exit(0);
   return;
   // report(6);
   // invert(std::vector<int>{1, 3});
   // invert(std::vector<int>{1, 4});
   // invert(std::vector<int>{2, 4});
   // invert(std::vector<int>{3, 4});
}
/*
我每次只需要暴力操作一下操作之后不劣的是不是就对了

*/