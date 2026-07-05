#include "perm.h"
#include<cstdio>

void init(int c, int t) {
   return;
}
bool T[30005];
int lim;
std::vector<int> A;
int gettrash(){
   while(T[lim])lim--;
   return lim;
}
void solve(int lt,int rt,int L,int R,int mex){
   // std::printf("%d %d %d %d\n",lt,rt,L,R);
   if(lt==rt){
      A[lt]=std::max(L,R);
      return;
   }
   if(L>-1&&R>-1){
      if(L<R)solve(lt,rt-1,L,-1,R);
      else solve(lt+1,rt,-1,R,L);
   }
   if(L<0){
      L=query(lt+1,rt);
      if(L==mex){
         A[lt]=gettrash();
         T[A[lt]]=true;
         solve(lt+1,rt,-1,R,mex);
         return;
      }
      A[lt]=L,T[L]=true;
      solve(lt,rt,L,R,0);
      return;
   }
   if(R<0){
      R=query(lt,rt-1);
      if(mex==R){
         A[rt]=gettrash();
         T[A[rt]]=true;
         solve(lt,rt-1,L,-1,mex);
         return;
      }
      A[rt]=R,T[R]=true;
      solve(lt,rt,L,R,0);
      return;
   }
   return;
}
std::vector<int> perm(int n) {
   for(int i=0;i<n;i++)T[i]=false;
   lim=n-1;
   A.clear();
   A.resize(n);
   int lt=0,rt=n-1;
   int L=query(lt+1,rt);
   int R=query(lt,rt-1);
   A[lt]=L,A[rt]=R;
   T[L]=T[R]=true;
   solve(lt,rt,L,R,0);
   return A;
}
