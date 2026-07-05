#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t,n,m;
int a[N],b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        cin>>a[i];
        for(int j=1;j<=m;j++)
        cin>>b[j];
        int sum=0;
        for(int i=1;i<=n;i++)
        sum^=a[i];
        for(int i=1;i<=m;i++)
        sum^=b[i];
        if(sum!=0)cout<<"No"<<endl;
        else {
            cout<<"Yes"<<endl;
            for(int i=1;i<n;i++)
            cout<<1<<' ';
            cout<<endl;
        }
    }
    return 0;
}
