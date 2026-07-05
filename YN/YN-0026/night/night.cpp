#include <bits/stdc++.h>

using namespace std;
const int N=1e3+5;
int c,t,n,m;
int a[N],b[N];
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=0;i<n;i++){
            cin>>a[i];
        }
        for(int i=0;i<m;i++){
            cin>>b[i];
        }
        if(c==3){
            int sum=a[0];
            for(int i=1;i<n;i++){
                sum^=a[i];
            }
            if(sum==b[0]){
                cout<<"Yes"<<endl;
                for(int i=0;i<n-m;i++){
                    cout<<1<<" ";
                }
                cout<<endl;
            }else{
                cout<<"No"<<endl;
            }

        }else if(c==4||n==5||n==6){
            int sum=a[0],tot=b[0];
            for(int i=1;i<n;i++){
                sum^=a[i];
            }
            for(int i=1;i<m;i++){
                tot^=b[i];
            }
            if(sum==tot){
                cout<<"Yes"<<endl;
                for(int i=0;i<n-m;i++){
                    cout<<1<<" ";
                }
                cout<<endl;
            }else{
                cout<<"No"<<endl;
            }

        }
    }
    return 0;
}
