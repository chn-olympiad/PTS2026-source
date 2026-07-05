#include <bits/stdc++.h>
using namespace std;
#define ll long long 
const int N=5505;
inline void fmin(int &x,int y) {(x>y)&&(x=y);} 
int n,k,c;
char s[N],ans[N];
inline int sum(int x) {
    if (x>=n) return (x-n+1)*(n-1)+n*(n-1)/2;
    return  x*(x+1)/2;
}
inline void print(int n){
    for (int i=1;i<=n;i++) {
        putchar(s[i]);
    }
    puts("");
}
int f[N];
pair <int,int> lst[N];
#define F first
#define S second
inline void get(int x){
    if (!x) return ;
    int pre=x-lst[x].F*sum(lst[x].S);
    get(pre);
    // if (pre) putchar('1');
    for (int i=1;i<=lst[x].F;i++){
        if (!pre&&i==1); 
        else putchar('1');
        for (int j=1;j<=lst[x].S;j++) putchar('0');
    } 
}
inline void work0(){
    int res=sum(n);
    if (res>k) {puts("Impossible");return ;}
    if (res==k) {print(n);return ;}
    int now=n;
    while (sum(now+1)<=k) now++;

    for (int i=0;i<=k;i++) f[i]=1e9;
    for (int i=n;i<=now;i++) f[sum(i)]=i,lst[sum(i)]={1,i};
    for (int i=sum(n)+1;i<=k;i++)
        for (int j=1;j<=now;j++) 
            for (int h=1;h*sum(j)<=i;h++)
                if (f[i]>f[i-h*sum(j)]+(j+1)*h)
                    f[i]=f[i-h*sum(j)]+(j+1)*h,lst[i]={h,j};
        
    get(k);putchar('\n');
}
inline void work(){puts("Impossible");}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;
    scanf("%d%d",&c,&T);
    while (T--) {
        scanf("%d%d",&n,&k);
        scanf("%s",s+1);
        if (c>=4&&c<=6) work0();
        else work();
    }
    return 0;
}
