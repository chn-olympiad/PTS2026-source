#include<bits/stdc++.h>
using namespace std;
using u64=long long;
const int N=505;
int sid,n,m,a[N],b[N],ans[N];
bool DFS(int i,int l,int r){
    if(i==n-m){
        for(int i=l;i<=r;++i){
            if(a[i]!=b[i-l+1]) return 0;
        }
        return 1;
    }
    {
        ans[i]=1;
        int tmp=a[r+1];
        a[r+1]=a[l]^a[l+1];
        if(DFS(i+1,l+2,r+1)) return 1;
        a[r+1]=tmp;
    }
    {
        ans[i]=2;
        int tmp=a[l-1];
        a[l-1]=a[r]^a[r-1];
        if(DFS(i+1,l-1,r-2)) return 1;
        a[l-1]=tmp;
    }
    return 0;
}
void Work(){
    cin>>n>>m;
    int sum=0;
    for(int i=n-m+1;i<=n-m+n;++i) cin>>a[i],sum^=a[i];
    for(int i=1;i<=m;++i) cin>>b[i],sum^=b[i];
    if(sum){
        puts("No");
        return ;
    }
    if(m==1){
        puts("Yes");
        for(int i=0;i<n-m;++i) printf("1 ");
        puts("");
        return ;
    }
    if(DFS(0,n-m+1,n-m+n)){
        puts("Yes");
        for(int i=0;i<n-m;++i) printf("%d ",ans[i]);
        puts("");
    }else{
        puts("No");
    }
}
int main(){
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    int T;
    cin>>sid>>T;
    while(T--) Work();
    fclose(stdin),fclose(stdout);
    return 0;
}