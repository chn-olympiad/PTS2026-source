#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
int a[250],b[250];
int main(){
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
        if(m-n%3!=0){
            cout<<"No"<<endl;
        }
        else{

            int t=0;
            for(int i=3;i<n;i++)t^= a[i];
            for(int i=3;i<m;i++)t^= a[i];
            if(a==0){cout<<"Yes"<<endl;
            for(int i=0;i<(m-n)*2/3;i++)cout<<2<<" ";
            for(int i=0;i<(m-n)*1/3;i++)cout<<1<<" ";
            cout<<endl;
        }
            else cout<<"No"<<endl;
        }
    }
}
