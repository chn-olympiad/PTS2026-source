#include<bits/stdc++.h>
using namespace std;
int testid,T;
int n,m;
int A[1005];
int B[1005];
vector<int> U;
bool dfs(int cur,int lt,int rt){
   // printf("lt=%d rt=%d\nn,lt,rt";)
   if(rt-lt+1==m){
      bool flg=false;
      for(int i=lt;i<=rt;i++){
         if((A[i]^B[i-lt+1]))flg=true;
      }
      if(!flg){
         return true;
      }
      return false;
   }
   int val=A[lt]^A[lt+1];
   swap(val,A[rt+1]);
   U.push_back(1);
   if(dfs(cur+1,lt+2,rt+1))return true;
   U.pop_back();
   swap(val,A[rt+1]);
   val=A[rt]^A[rt-1];
   swap(val,A[lt-1]);
   U.push_back(2);
   if(dfs(cur+1,lt-1,rt-2))return true;
   U.pop_back();
   swap(val,A[lt-1]);
   return false;
}
void solve(){
   scanf("%d%d",&n,&m);
   for(int i=1;i<=n;i++){
      scanf("%d",&A[i]);
   }
   for(int i=1;i<=m;i++){
      scanf("%d",&B[i]);
   }
   if(m==1){
      int XOR=0;
      for(int i=1;i<=n;i++){
         XOR^=A[i];
      }
      if(XOR==B[1]){
         puts("Yes");
         for(int i=1;i<n;i++){
            printf("%d ",1);
         }
         puts("");
         return;
      }
      puts("No");
      return;
   }
   U.clear();
   for(int i=1;i<=n;i++)A[i+n]=A[i];
   if(dfs(0,n+1,2*n)){
      puts("Yes");
      for(int v:U)printf("%d ",v);
      puts("");
   }
   else{
      puts("No");
   }
   return;
}
int main(){
   freopen("night.in","r",stdin);
   freopen("night.out","w",stdout);
   scanf("%d%d",&testid,&T);
   while(T--)solve();
   return 0;
}