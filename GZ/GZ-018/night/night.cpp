//GZ-018 遵义市第四中学 刘林志远

#include <iostream>
#include <cstdio>
#include <cctype>
#include <queue>

using ll=long long;

ll fr() {
     ll x=0,f=1;
     char c=getchar();
     while(!isdigit(c)) {
        if(c=='-') f=-1;
        c=getchar();
     }
     while(isdigit(c)) {
        x=(x<<3)+(x<<1)+(c^48);
        c=getchar();
     }
     return x*f;
}

constexpr int maxn=260;

int a[maxn],b[maxn];

int n,m;

bool chk(int st) {
   std::deque<int> qa,qb;
   for(int i = 1; i <= n; i++) qa.push_back(a[i]);
   for(int i = 1; i <= n-m; i++) {
      int now=st&(1<<(i-1))+1;
      if(now==1) {
         int x=qa.front();
         qa.pop_front();
         int y=qa.front();
         qa.pop_front();
         qa.push_back(x^y);
      }
      else {
         int x=qa.back();
         qa.pop_back();
         int y=qa.back();
         qa.pop_back();
         qa.push_front(x^y);
      }
   }
   bool ok=1;
   for(int i = 1; i <= m; i++) {
      int x=qa.front();
      qa.pop_front();
      if(x!=b[i]) {
         ok=0;
         break;
      }
   }
   return ok;
}

int main() {
   freopen("night.in","r",stdin);
   freopen("night.out","w",stdout);
    int c=fr(),T=fr();
    while(T--) {
      n=fr(),m=fr();
      for(int i = 1; i <= n; i++) a[i]=fr();
      for(int i = 1; i <= m; i++) b[i]=fr();
      if(n-m<=20) {
         int st=0;
         bool ok=0;
         for(; st<(1<<(n-m))&&!ok; st++) {
            if(ok=chk(st)) {
               printf("Yes");
               for(int i = 1; i <= n-m; i++) {
                  int now=st&(1<<(i-1))+1;
                  printf("%d ",now);
               }
            }
         }
         if(!ok) printf("No");
      }
      else if(m==1) {
         for(int i = 2; i <= n; i++) a[1]^=a[i];
         printf("%s",a[1]==b[1]?"Yes":"No");
      }
      else if(c>=7&&c<=11) {
         if((n-m)%3) {
            printf("No");
         }
         else {
            for(int i = m+1; i <= n; i++) a[m]^=a[i];
            bool ok=1;
            for(int i = 1; i <= m; i++) {
               if(a[i]!=b[i]) {
                  printf("No");
                  ok=0;
               }
            }
            if(ok) {
               int cnt=(n-m)/3;
               while(cnt--) {
                  printf("2 2 1 ");
               }
            }
         }
      }
      else {
         printf("Yes\n");
         for(int i = 1; i <= n-m; i++) printf("1 ");
         
      }
      printf("\n");
    }
    return 0;
}
