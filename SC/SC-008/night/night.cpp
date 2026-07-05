#include<bits/stdc++.h>
using namespace std;

const int maxn=1e3+10;
int arr[maxn],brr[maxn];
int n,m;
bool chk(int pos){
    deque<int> q;
    for(int i=1;i<=n;i++) q.push_back(arr[i]);
    int a,b;
    for(int i=0;i<n-m;i++){
        if(!((pos>>i)&1)){
            a=q.front(),q.pop_front();
            b=q.front(),q.pop_front();
            q.push_back(a^b);
        }else{
            a=q.back(),q.pop_back();
            b=q.back(),q.pop_back();
            q.push_front(a^b);
        }
    }
    for(int i=1;i<=m;i++){
        if(brr[i]!=q.front()) return false;
        q.pop_front();
    }
    return true;
}
void solve(){
    
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++){
        scanf("%d",&arr[i]);
    }
    for(int j=1;j<=m;j++){
        scanf("%d",&brr[j]);
    }
    if(n==m){
        bool f=false;
        for(int i=1;i<=n;i++){
            if(arr[i]!=brr[i]) f=true;
        }
        if(!f){
            printf("Yes\n\n");
        }else{
            printf("No\n");
        }
        return;
    }
    if(m==1){
        int sum=0;
        for(int i=1;i<=n;i++){
            sum^=arr[i];
        }
        if(sum==brr[1]){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++){
                printf("1 ");
            }
            printf("\n");
        }else{
            printf("No\n");
        }
    }else if(n-m<=20){
        for(int i=0;i<1<<(n-m);i++){
            if(chk(i)){
                printf("Yes\n");
                for(int j=0;j<(n-m);j++){
                    printf("%d ",((i>>j)&1)+1);
                }
                printf("\n");
                return;
            }
        }
        printf("No\n");
    }else{

        int sum=0;
        for(int i=1;i<=n;i++){
            sum^=arr[i];
        }
        for(int j=1;j<=m;j++){
            sum^=brr[j];
        }
        if(sum==0){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++) printf("1 ");
            printf("\n");
        }else{
            printf("No\n");
        }
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        solve();
    }
}