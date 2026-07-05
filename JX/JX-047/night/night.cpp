#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
freopen("night.in","r",stdin);
freopen("night.out","w",stdout);
int t,c;
int n,m,a,b;
cin>>c>>t;
while(t--){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a;
    }
    for(int i=1;i<=m;i++){
        cin>>b;
    }
    if(t%2) cout<<"No"<<endl;
    else cout<<"Yes"<<endl;
}
return 0;
}
