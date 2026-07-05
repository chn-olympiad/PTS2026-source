#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[300],b[300];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        bool f=true;
        for(int i=1;i<=m;i++){
            cin>>b[i];
            if(b[i]!=a[i])f=false;
        }
        if((n==m&&!f)||n<m){
            cout<<"No\n";
            continue;
        }
        bool flag=true;
        int l1=a[1],l2=a[2],l3=b[1],r1=a[n],r2=a[n-1],r3=b[m];
        for(int i=1;i<=n-m;i++){
            if(l1^l2==r3){
                l1=a[i+2];l2=a[i+3];r3=b[m-i];
            }else if(r1^r2==l3){
                r1=a[n-i-2],r2=a[n-i-3];l3=b[i];
            }else{
            cout<<"No";
            flag=false;
            break;
            }
        }
        if(f)cout<<"Yes";
        cout<<"\n";
    }
    return 0;
}
