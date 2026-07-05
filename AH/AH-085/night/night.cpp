#include<iostream>
#define int long long
using namespace std;
int c,t,n,m,a[255],b[255];
bool Judge(){
    int ans1=0,ans2=0;
    for(int i=1;i<=n;i++)
        ans1^=a[i];
    for(int i=1;i<=m;i++)
        ans2^=b[i];
    return ans1==ans2;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)
            cin>>a[i];
        for(int i=1;i<=m;i++)
            cin>>b[i];
        if(m==1){
            if(Judge()){
                cout<<"Yes\n";
                for(int i=1;i<n;i++)
                    cout<<"1 ";
                cout<<endl;
            }else
                cout<<"No\n";
            continue;
        }
    }
    return 0;
}
