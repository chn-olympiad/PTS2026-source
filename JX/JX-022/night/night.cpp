#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e3+5;
int a[N],tmp[N],b[N],n,m,hd,tl;
int main(){
    //freopen("input.in","r",stdin);
    //freopen("1.out","w",stdout);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;scanf("%d%d",&C,&T);
    while(T--){
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++)scanf("%d",&a[i]);
        for(int i=1;i<=m;i++)scanf("%d",&b[i]);
        if(C<=2){
            int ff=0;
            for(int i=0;i<(1<<n-m)&&!ff;i++){
                hd=n;tl=2*n-1;
                for(int j=hd;j<=tl;j++)
                tmp[j]=a[j-hd+1];
                for(int j=0;j<n-m;j++)
                if(i>>j&1)tmp[--hd]=tmp[tl]^tmp[tl-1],tl-=2;
                else tmp[++tl]=tmp[hd]^tmp[hd+1],hd+=2;
                int kk=1;
                for(int j=hd;j<=tl&&kk;j++)
                kk&=b[j-hd+1]==tmp[j];
                if(kk){
                    puts("Yes");
                    for(int j=0;j<n-m;j++)
                    if(i>>j&1)printf("2 ");
                    else printf("1 ");
                    ff=1;puts("");
                }
            }
            if(!ff)puts("No");
        }
        else if(C==3){
            int res=0;
            for(int i=1;i<=n;i++)
            res^=a[i];
            if(res==b[1]){
                puts("Yes");
                for(int i=1;i<n;i++)
                printf("1 ");
                puts("");
            }
            else puts("No");
        }
    }
    return 0;
}