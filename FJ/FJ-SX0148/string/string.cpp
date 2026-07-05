#include<bits/stdc++.h>
using namespace std;
const int Siz=1<<18;char buf[Siz],*p1=buf,*p2=buf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,Siz,stdin),p1==p2)?EOF:*p1++
int read(){
    int a=0;char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9') a=a*10+ch-'0',ch=getchar();
    return a;
}
const int N=210,M=3010;
int n,k,a[N],b[N];
namespace Sub1{
int cmp(int l,int r){
    for(int i=l;i<=min(l+n-1,r);i++){
        if(b[i]<a[i-l+1]) return 1;if(b[i]>a[i-l+1]) return -1;
    }return n-(r-l+1);
}
void solve(){
    memset(a,0,sizeof(a));memset(b,0,sizeof(b));
    n=read(),k=read();char ch=getchar();while(ch<'0'||ch>'1') ch=getchar();
    for(int i=1;i<=n;i++,ch=getchar()) a[i]=ch-'0';
    for(int m=n;m<=15;m++){
        for(int z=0;z<(1<<m);z++){
            for(int i=1,x=z;i<=m;i++,x>>=1) b[i]=x&1;
            int cnt=0,fl=0;for(int i=1;i<=m;i++) for(int j=i;j<=m;j++){
                int t=cmp(i,j);cnt+=(t>0),fl+=(t==0);
            }
            if(cnt==k&&fl>0){
                for(int i=1;i<=m;i++) printf("%d",b[i]);printf("\n");return;
            }//printf("\n");
        }
    }printf("Impossible\n");
}
int Main(){
    int T=read();while(T--) solve();return 0;
}
}
namespace Sub2{
int w[M],f[M],g[M],m;
void solve(){
    n=read(),k=read();char ch=getchar();while(ch<'0'||ch>'1') ch=getchar();
    for(int i=1;i<=n;i++,ch=getchar()) a[i]=ch-'0';
    if((n-1)*(n+2)/2>k) return printf("Impossible\n"),void();
    for(int i=1;i<n;i++) w[i]=i*(i+1)/2;
    for(int i=n;i;i++){
        w[i]=(n-1)*(2*i-n+2)/2;if(w[i]>k){m=i-1;break;}
    }
    memset(f,0x3f,sizeof(f));f[0]=0;
    for(int i=1;i<=m;i++) for(int j=w[i];j<=k;j++)
        if(f[j-w[i]]+i+1<=f[j]) f[j]=f[j-w[i]]+i+1,g[j]=i;
    int mn=INT_MAX,ii=0;
    for(int i=n;i<=m;i++) if(mn>i+f[k-w[i]]) mn=i+f[k-w[i]],ii=i;
    int z=k-w[ii];for(int u=1;u<=ii;u++) printf("0");
    while(z){printf("1");for(int u=1;u<=g[z];u++) printf("0");z-=w[g[z]];}
    printf("\n");
}
int Main(){
    int T=read();while(T--) solve();return 0;
}
}
signed main(){
    freopen("string.in","r",stdin);freopen("string.out","w",stdout);
    int c=read();if(c<=3) return Sub1::Main();
    if(4<=c&&c<=6) return Sub2::Main();
    return 0;
}