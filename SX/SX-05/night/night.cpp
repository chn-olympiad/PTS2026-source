#include<bits/stdc++.h>
using namespace std;
const int N=5050,M=998244353;
#define int long long
int n,m,a[N],b[N],res[N],c,T;
void solve(){
    cin>>n>>m;
    a[0]=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        a[0]^=a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
        a[0]^=b[i];
    }
    if(a[0]){
        cout<<"No\n";
        return ;
    }
    if(m==1){
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<"1 ";
        cout<<'\n';
        return ;
    }
    if(c<=2){
        for(int i=0;i<(1<<n-m);i++){
            int l=2*n,r=3*n-1;
            for(int j=1;j<=n;j++)res[l+j-1]=a[j];
            vector<int>ans;
            for(int j=0;j<n-m;j++){
                int now=(i>>j)&1;
                ans.push_back(now+1);
                if(now==0){
                    res[++r]=res[l]^res[l+1];
                    l+=2;
                }else{
                    res[--l]=res[r]^res[r-1];
                    r-=2;
                }
            }
            bool f=1;
            for(int j=1;j<=m;j++){
                if(res[l+j-1]!=b[j]){
                    f=0;
                    break;
                }
            }
            if(f){
                cout<<"Yes\n";
                for(int x:ans)cout<<x<<' ';
                cout<<'\n';
                return ;
            }
        }
        cout<<"No\n";
        return ;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++)cout<<"1 ";
    cout<<'\n';  
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--)solve();
    return 0;
}