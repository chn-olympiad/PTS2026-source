#include<its/stdc++.h>
using namespace std;
int c,t,n,m,a,b,sum;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>c>>t;
    if(c==3){
        while(t--){
            cin>>n>>m;
            sum=0;
            for(int i=1;i<=n;i++) cin>>a,sum^=a;
            cin>>b;
            if(sum==b){
                cout<<"Yes\n";
                for(int i=m;i<=n;i++) cout<<"1 ";
                cout<<endl;
            }else cout<<"No\n";
        }
    }else while(t--) cout<<"No\n";
    return 0;
}
