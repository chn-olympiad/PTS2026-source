#include<bits/stdc++.h>
using namespace std;
const int N=250+5;
int C,T;
int n,m;
int a[N],b[N];
int c[N];
int main(){
    freopen("night.in","r",stdin);
    
    freopen("night.out","w",stdout);
    cin>>C>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)
            scanf("%d",a+i);

        for(int i=1;i<=m;i++)
            scanf("%d",b+i);
        if(m==1){
            int sum=0;
            for(int i=1;i<=n;i++){
                sum^=a[i];
            }
            if(sum==b[1]){
                puts("Yes");
                for(int i=1;i<=n-m;i++)cout<<"1"<<" ";
            }
            else {
                puts("No");
            }
            continue;
        }
        if(n==m){
            int flag=0;
            for(int i=1;i<=n;i++){
                if(a[i]!=b[i])flag=1;
            }
            if(!flag){
                puts("Yes");
                puts("");
            }
            else puts("No");
            continue;
        }
        int F=0;
        for(int st=0;st<(1<<n-m);st++){
            for(int j=1;j<=n;j++)
                c[j+n]=a[j];
            int l=n+1,r=n+n;
            for(int i=0;i<(n-m);i++){
                if(st&1<<i){
                    c[l-1] = (c[r]^c[r-1]);
                    l--;
                    r-=2;
                }
                else {
                    c[r+1] = (c[l]^c[l+1]);
                    r++;
                    l+=2;
                }
            }
            int flag=0;
            for(int i=l;i<=r;i++){
                if(c[i] != b[i-l+1]){
                    flag=1;
                    break;
                }
            }
            if(!flag){
                F=1;
                puts("Yes");
                for(int i=0;i<(n-m);i++){
                    if(st&1<<i){
                        cout<<"2"<<" ";
                    }else cout<<"1"<<" ";
                }puts("");
                break;
            }
        }
        if(!F){
            puts("No");
        }
    }

    return 0;
}
//g++ night.cpp -o night.exe -std=gnu++14 -O2 -static