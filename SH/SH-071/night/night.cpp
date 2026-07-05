#include<bits/stdc++.h>
using namespace std;
const int N=259;
int C,T,n,m,a[N],b[N],c[3*N];
void solvebf(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(n==m){
        for(int i=1;i<=n;i++)if(a[i]!=b[i]){
            puts("No");
            return;
        }
        puts("Yes");
        puts("");
        return;
    }
    for(int p=0;p<(1<<n-m);p++){
        for(int i=1;i<=n;i++) c[i+n]=a[i];
        int l=n+1,r=2*n;
        for(int i=0;i<n-m;i++){
            if(p&(1<<i)){
                r++;
                c[r]=c[l]^c[l+1];
                l+=2;
            }
            else{
                l--;
                c[l]=c[r]^c[r-1];
                r-=2;
            }
        }
        bool flag=1;
        for(int i=l;i<=r;i++)if(c[i]!=b[i-l+1]){
            flag=0;
            break;
        }
        if(flag){
            puts("Yes");
            for(int i=0;i<n-m;i++){
                if(p&(1<<i)) cout<<"1 ";
                else cout<<"2 ";
            }
            puts("");
            return;
        }
    }
    puts("No");
}
void solve1(){
    cin>>n>>m;int s=0;
    for(int i=1;i<=n;i++) cin>>a[i],s^=a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(s==b[1]){
        puts("Yes");
        for(int i=1;i<=n-m;i++) cout<<"1 ";
        puts("");
    }
    else puts("No");
}
void solve111(){
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>T;
    while(T--){
        if(C<=2) solvebf();
        else if(C==3) solve1();
        //else if() solve111();
        else;
    }
    return 0;
}
