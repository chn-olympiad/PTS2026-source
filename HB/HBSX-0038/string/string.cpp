#include<bits/stdc++.h>
using namespace std;
#define spc putchar(' ')
#define enl putchar('\n')
int n,K,c;
int S[205];
int lmc[30],to[255];
bool flag=0;
bool ggg(int up){
    int tmp=0;
    for(int i=1;i<=up;i++){
        for(int j=i;j<=up;j++){
            int vis=0;
            for(int k=1;k<=min(j-i+1,n);k++){
                if(to[i+k-1]<S[k]){
                    vis=1;break;
                }
                if(to[i+k-1]>S[k]){
                    vis=-1;break;
                }
            }
            if(vis==1||(vis==0&&j-i+1<n))tmp++;
        }
    }
    return tmp==K;
}
void check(int up){
    for(int pre=0;pre<=up;pre++){
        for(int i=1;i<=pre;i++)to[i]=lmc[i];
        for(int i=1;i<=n;i++)to[pre+i]=S[i];
        for(int i=pre+1;i<=up;i++)to[n+i]=lmc[i];
        if(ggg(up+n)){
            for(int i=1;i<=up+n;i++)printf("%d",to[i]);
            flag=1;
            enl;
            break;
        }
    }
}
void dfs(int now,int up){
    if(flag)return;
    if(now==up+1){
        check(up);
        return;
    }
    lmc[now]=0;
    dfs(now+1,up);
    if(flag)return;
    lmc[now]=1;
    dfs(now+1,up);
    if(flag)return;
}
void solve(){
    cin>>n>>K;
    bool fl=0;
    for(int i=1;i<=n;i++)scanf("%1d",&S[i]);
    for(int i=1;i<=n;i++)if(S[i])fl=1;
    // if(fl==0){
    //     int t=n*(n-1)/2+n-1;
    //     if(t>K)puts("Impossible");
    //     else{
    //         for(int i=1;i<=n-1+(K-t)/(n-1);i++)putchar('0');
    //         enl;
    //     }
    //     return;
    // }
    flag=0;
    for(int i=1;i<=15;i++){
        dfs(1,i);
        if(flag)break;
    }
    if(flag==0)puts("Impossible");
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int _;cin>>c;cin>>_;
    while(_--){
        solve();
    }
    return 0;
}