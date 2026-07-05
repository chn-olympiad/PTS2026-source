#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e3+5;
char a[N],b[N];
int n,k;
bool check1(int len,int S){
    for(int i=0;i<len;i++)
    b[i+1]=(S>>i&1)+'0';
    //cout<<len<<" "<<S<<endl;
    //for(int i=1;i<=len;i++)cout<<b[i];cout<<endl;
    for(int i=1;i<=len-n+1;i++){
        int ff=1;
        for(int j=1;j<=n&&ff;j++)
        if(a[j]!=b[i+j-1])ff=0;
        if(ff)return 1;
    }
    return 0;
}
bool check2(int len,int S){
    int ss=0;
    for(int i=1;i<=len;i++)
    for(int j=i;j<=len;j++){
        int ff=2;
        for(int k=1;k<=min(n,j-i+1);k++)
        if(b[i+k-1]==a[k])continue;
        else if(b[i+k-1]<a[k]){ff=1;break;}
        else{ff=0;break;}
        if(ff==1||(ff==2&&j-i+1<n))ss++;
    }
    return ss==k;
}
int f[3005],g[3005];
int main(){
    //freopen("input.in","r",stdin);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;scanf("%d%d",&C,&T);
    while(T--){
        scanf("%d%d",&n,&k);
        scanf("%s",a+1);
        if(C<=3||C>=7){
            int ff=0;
            for(int i=n;!ff&&i<=15;i++)
            for(int j=0;!ff&&j<(1<<i);j++)
            if(check1(i,j)&&check2(i,j)){
                for(int k=0;k<i;k++)
                putchar((j>>k&1)+'0');ff=1;
            }
            if(!ff)puts("Impossible");
            else puts("");
        }
        else if(C<=6){
            int res=n*(n-1)/2+n-1;
            if(res>k)puts("Impossible");
            else{
                memset(f,63,sizeof(f));f[0]=0;
                for(int i=1;i<=k;i++)
                for(int j=1;j<n&&j*(j+1)/2<=i;j++){
                    int w=f[i-j*(j+1)/2]+j+1;
                    if(w<f[i])f[i]=w,g[i]=j;
                }
                int ss=f[k-res],t=k-res,c=0;
                for(int i=1;res+i*(n-1)<=k;i++){
                    int w=i+f[k-res-i*(n-1)];
                    if(w<ss)ss=w,t=k-res-i*(n-1),c=i;
                }
                if(ss>1e5)puts("Impossible");
                else{
                    for(int i=1;i<=n+c;i++)putchar('0');
                    int now=t;
                    while(now){
                        int r=g[now];
                        putchar('1');
                        for(int i=1;i<=r;i++)putchar('0');
                        now-=r*(r+1)/2;
                    }
                    puts("");
                }
            }
        }
    }
    return 0;
}