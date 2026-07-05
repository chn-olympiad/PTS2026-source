#include<bits/stdc++.h>
using namespace std;
int a[300],b[300],n,m,step[300];
bool flag=0;
void solve(int c[],int cnt,int s,int t){
    if(cnt==n-m){
        bool fl=1;
        for(int i=s;i<=t;i++){
            if(c[i]!=b[i-s+1]){
                fl=0;
                break;
            }
        }
        if(fl)flag=1;
        return;
    }
    c[t+1]=c[s]^c[s+1];
    step[cnt]=1;
    solve(c,cnt+1,s+2,t+1);
    if(flag)return;
    c[s-1]=c[t]^c[t-1];
    step[cnt]=2;
    solve(c,cnt+1,s-1,t-2);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    scanf("%d%d",&c,&t);
    while(t--){
        flag=0;
        memset(a,-1,sizeof(a));
        scanf("%d%d",&n,&m);
        for(int i=20;i<=n+19;i++)scanf("%d",&a[i]);
        for(int i=1;i<=m;i++)scanf("%d",&b[i]);
        solve(a,0,20,n+19);
        if(flag)cout<<"Yes\n";
        else cout<<"No\n";
        for(int i=0;i<n-m;i++){
            cout<<step[i]<<" ";
        }
        cout<<"\n";
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
