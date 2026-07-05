#include <bits/stdc++.h>
using namespace std;
#define ll long long 
inline int read(){
    int d=0,f=0;char ch=getchar();
    while (!isdigit(ch)) f|=(ch=='-'),ch=getchar();
    while (isdigit(ch)) d=d*10+ch-'0',ch=getchar();
    return f?-d:d;
}
const int N=255;
int n,m,a[N],b[N],sum,s;
inline void work(){
    n=read(),m=read();sum=s=0;
    for (int i=1;i<=n;i++) a[i]=read(),sum^=a[i];
    for (int i=1;i<=m;i++) b[i]=read(),s^=b[i];
    if (sum==s) {
        puts("Yes");
        for (int i=1;i<=n-m;i++) putchar('1'),putchar(' ');
        putchar('\n');
    }
    else puts("No");
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c=read(),T=read();
    while (T--) work();
    return 0;
}