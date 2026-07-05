//GZ-018 遵义市第四中学 刘林志远

#include <iostream>
#include <cstdio>
#include <cctype>
#include <cstring>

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

std::string s;

int main() {
   freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
   int c=fr(),T=fr();
   int n=fr(),k=fr();
   while(T--) {
      std::cin>>s;
      if(c>=7&&c<=9) {
         int tk=k;
         if(k<=n*(n-1)/2) {
            int cnt=0;
            while(tk>0) tk-=++cnt;
            if(tk==0) {
               if(cnt==n) {while(n--) printf("0");}
               else if(cnt) {while(cnt--) printf("1"); }
            }
         }
         else {
            k-=(n-1)*(n-2)/2;
            if(!(k%n)) {
               int cnt=n-1+k/n;
               while(cnt--) printf("0");
            }
            else if(!(k%(n-1))) {
               int cnt=n-1+k/(n-1);
               while(cnt--) printf("1");
            }
         }
      }
      else printf("Impossible");
      printf("\n");
   }
   return 0;
}
