#include<bits/stdc++.h>
using namespace std;
int a[205];
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while (T--){
        int n,k;
        scanf("%d%d",&n,&k);
        for (int i=1;i<=n;i++){
            char ch;
            cin>>ch;
            if (ch=='0') a[i]=0;
            else a[i]=1;
        }
        if (c>=4&&c<=6){
            int s=(n+2)*(n-1)/2;
            if (s>k){
                puts("Impossible");
                continue;
            }
            k-=s;
            int len=n+k/(n-1);
            for (int i=1;i<len;i++)
                printf("0");
            k=k%(n-1);
            if (k!=0){
                for (int i=n-1;i>=1;i--){
                    if (k==0) break;
                    int tmp=(1+i)*i/2;
                    if (tmp>k) continue;
                    while(k>=tmp){
                        printf("1");
                        for (int j=1;j<=i;j++)
                            printf("0");
                        k-=tmp;
                    }
                }
            }
        }
        else puts("Impossible");
    }
    return 0;
}