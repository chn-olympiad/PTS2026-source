#include <bits/stdc++.h>
using namespace std;
int read(){
    int ret=0,f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-')f=-f;ch=getchar();}
    while( isdigit(ch)){ret=(ret<<3)+(ret<<1)+(ch&15);ch=getchar();}
    return ret*f;
}
int c,T,n,m;
mt19937 rnd(time(0));
int get(int n){
    return rnd()%n+1;
}
int a[255];
int main(){
    c=4,T=30;
    printf("%d %d\n",c,T);
    while(T--){
        int n=rnd()%16+3,m=2,V1=0,V2=0,p=rnd()%n+1,V=0;
        printf("%d %d\n",n,m);
        for(int i=1;i<=n;++i){
            int v=get(1<<30);V^=v;
            printf("%d%c",v," \n"[i==n]);
            if(i<=p) V1^=v;
            else V2^=v;
        }
        int v=get(1<<30);
        printf("%d %d\n",V1,V2);
        // for(int i=1;i<=m;++i) printf("%d%c",," \n"[i==m]);
    }
    return 0;
}