//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],an1,an2,b[N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--){
        an1=an2=0;
        cin>>n>>m;
        for(int i=1;i<=n;++i){
            cin>>a[i];
            an1^=a[i];
        }
        for(int i=1;i<=m;++i){
            cin>>b[i];
            an2^=b[i];
        }
        if(an1==an2){
            cout<<"Yes"<<"\n";
            for(int i=1;i<=n-m;++i){
                cout<<i%2+1<<" ";
            }
            cout<<"\n";
        }else{
            cout<<"No"<<"\n";
        }
    }
    return 0;
}
