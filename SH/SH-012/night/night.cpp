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
const long long N=1105;
long long c,ttt,n,m,a[N],b[N],t[N],ans[N];
bool isok;
void dfs(long long p,long long l,long long r){
    if(p==n-m+1){
        isok=true;
        for(int i=l;i<=r;i++){
            if(t[i]!=b[i-l+1]){
                isok=false;break;
            }
        }
        return;
    }
    long long temp1=t[l],temp2=t[l+1];t[r+1]=temp1^temp2;ans[p]=1;dfs(p+1,l+2,r+1);t[l]=temp1;t[l+1]=temp2;
    if(isok){
        return;
    }
    temp1=t[r-1];temp2=t[r];t[l-1]=temp1^temp2;ans[p]=2;dfs(p+1,l-1,r-2);t[r-1]=temp1;t[r]=temp2;return;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    c=read();ttt=read();
    while(ttt--){
        n=read();m=read();isok=false;
        for(int i=1;i<=n;i++){
            a[i]=read();
        }
        for(int i=1;i<=m;i++){
            b[i]=read();
        }
        if(m==1){
            for(int i=1;i<=n;i++){
                b[1]^=a[i];
            }
            if(b[1]==0){
                printf("Yes\n");
                for(int i=1;i<n;i++){
                    putchar('1');putchar(' ');
                }
                putchar('\n');
            }
            else{
                printf("No\n");
            }
        }
        else{
            for(int i=1;i<=n;i++){
                t[n+i]=a[i];
            }
            dfs(1,n+1,n*2);
            if(isok){
                printf("Yes\n");
                for(int i=1;i<=n-m;i++){
                    write(ans[i]);putchar(' ');
                }
                putchar('\n');
            }
            else{
                printf("No\n");
            }
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
