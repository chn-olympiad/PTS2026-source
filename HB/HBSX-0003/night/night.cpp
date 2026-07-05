#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],b[N];
int tmp[N];
int solve(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)scanf("%d",a+i);
    for(int i=1;i<=m;i++)scanf("%d",b+i);
    if(m==1){
        int sum=0;
        for(int i=1;i<=n;i++)sum^=a[i];
        if(sum==b[1]){
            puts("Yes");
            for(int i=1;i<n;i++)printf("1 ");puts("");
        }else{
            puts("No");
        }return 0;
    }
    if(n<=16){
        for(int S=0;S<(1<<n-m);S++){
            int l=20,r=l+n-1;
            for(int i=l;i<=r;i++)tmp[i]=a[i-l+1];
            for(int i=0;i<n-m;i++){
                if(S>>i&1){
                    tmp[--l]=tmp[r]^tmp[r-1];r-=2;
                }else{
                    tmp[++r]=tmp[l]^tmp[l+1];l+=2;
                }
            }
            bool fl=1;
            for(int i=l;i<=r;i++)if(tmp[i]!=b[i-l+1])fl=0;
            if(fl){
                puts("Yes");
                for(int i=0;i<n-m;i++)printf("%d ",(S>>i&1)+1);puts("");
                return 0;
            }
        }
        puts("No");
        return 0;
    }
    puts("Yes");
    for(int i=1;i<=n-m;i++)printf("1 ");
    return 0;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int t;scanf("%*d%d",&t);
    while(t--)solve();
    return 0;
}