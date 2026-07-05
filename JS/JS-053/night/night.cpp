#include<bits/stdc++.h>
using namespace std;
const int C=250;
int a[255],b[255],n,m,fl,que[755],ans[255];
void dfs(int p,int L,int R){
    if(fl)return;
    if(p>n-m){
        bool f=1;
        // for(int i=L;i<=R;i++)cout<<que[i]<<" ";
        // cout<<endl;
        for(int i=0;L+i<=R;i++){
            if(b[i+1]!=que[L+i]){
                f=0;
                break;
            }
        }
        if(f==1){
            fl=1;
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<ans[i]<<" ";
            cout<<'\n';
        }
        return;
    }
    int x=que[L],y=que[L+1];
    que[R+1]=x^y;
    ans[p]=1;
    dfs(p+1,L+2,R+1);
    if(fl)return;
    que[L]=x,que[L+1]=y;
    x=que[R-1],y=que[R];
    que[L-1]=x^y;
    ans[p]=2;
    dfs(p+1,L-1,R-2);
    if(fl)return;
    que[R-1]=x,que[R]=y;
}
void solve(){
    cin>>n>>m;
    memset(que,0,sizeof(que));
    for(int i=1;i<=n;i++)cin>>a[i],que[i+C]=a[i];
    for(int i=1;i<=m;i++)cin>>b[i];fl=0;
    if(n-m<=16){
        dfs(1,1+C,n+C);
        if(!fl)cout<<"No\n";
    }
    else{
        cout<<"No\n";
    }
    // cout<<"------------\n";
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int T;cin>>T;cin>>T;
    while(T--)solve();
    // cout<<(1<<16)*1000<<endl;
}