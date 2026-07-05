#include<bits/stdc++.h>
using namespace std;
const int N=250+5;
int cc,t;
int n,m;
int a[N],b[N];
int vis[N];
int l,r,c[N];
int ans[N],flagg;
void dfs(int now){
    if(now==n-m+1){
        for(int i=1;i<=n;i++){
            c[n+i]=a[i];
        }
        l=n+1,r=2*n;
        for(int i=1;i<=n-m;i++){
            if(vis[i]){
                int x=(c[r]^c[r-1]);
                //cout<<x<<" ";
                r-=2;
                l--;
                c[l]=x;
            }
            else{
                int x=(c[l]^c[l+1]);
                //cout<<x<<" ";
                l+=2;
                r++;
                c[r]=x;
            }
        }
        /*cout<<"\n";
        if(vis[1]==0){
            cout<<l<<" "<<r<<"\n";
            for(int i=l;i<=r;i++){
                cout<<c[i]<<" ";
            }
            //cout<<"\n";
        }*/
        int flag=0;
        for(int i=1;i<=m;i++){
            if(c[l+i-1]!=b[i]){
                flag=1;
                break;
            }
        }
        if(flag==0){
            flagg=1;
            //cout<<"#"<<" ";
            for(int i=1;i<=n-m;i++){
                ans[i]=vis[i];
                //cout<<vis[i]<<" ";
            }
            //cout<<"\n";
        }
        return;
    }
    for(int i=0;i<=1;i++){
        vis[now]=i;
        dfs(now+1);
        vis[now]=0;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>cc>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1 || (n>16 || m>16)){
            int ans=0;
            for(int i=1;i<=n;i++){
                ans^=a[i];
            }
            if(ans!=b[1]){
                cout<<"No"<<"\n";
            }
            else{
                cout<<"Yes"<<"\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1"<<" ";
                }
                cout<<"\n";
            }
            continue;
        }
        else{
            if(n<=16 && m<=16){
                flagg=0;
                dfs(1);
                if(flagg==0){
                    cout<<"No"<<"\n";
                }
                else{
                    cout<<"Yes"<<"\n";
                    for(int i=1;i<=n-m;i++){
                        cout<<ans[i]+1<<" ";
                    }
                    cout<<"\n";
                }
            }
            continue;
        }
    }
}
