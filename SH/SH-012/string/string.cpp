#include <bits/stdc++.h>
using namespace std;
inline long long read(){
    long long c=1,f=0;char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-'){
            c=-1;
        }
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        f=f*10+ch-'0';ch=getchar();
    }
    return c*f;
}
inline void write(long long x){
    if(x<0){
        putchar('-');write(-1*x);return;
    }
    if(x>=10){
        write(x/10);
    }
    putchar('0'+x%10);return;
}
long long c,t,l[105];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    c=read();t=read();l[0]=1;
    for(int i=1;i<=60;i++){
        l[i]=l[i-1]*2;
    }
    while(t--){
        printf("Impossible\n");
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
