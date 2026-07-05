#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int a[N],n,T,id,m,b[N];
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>id>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(id==3){
            int tmp=0;
            for(int i=1;i<=n;i++) tmp^=a[i];
            if(tmp==b[1]){
                cout<<"Yes"<<'\n';
                for(int i=1;i<n;i++) cout<<1<<" ";
            }
            continue;
        }
        if(id<=6){
            int x,y=0;
            for(int i=1;i<=n;i++) y^=a[i];
            if((b[1]^b[2])!=y){
                cout<<"No"<<'\n';
                continue;
            }
            for(int i=3;i<n-1;i++){
                for(int j=i;j<n-1;j++){
                    x=0;
                    for(int k=i;k<=j;k++){
                        x^=a[i];
                    }
                    if(x==b[1]||x==b[2]){
                        cout<<"Yes"<<'\n';
                        for(int ppp=2;ppp<n;ppp++) cout<<1<<" ";
                        break;
                    }
                }
                if(x==b[1]||x==b[2]) break;
            }
            if(x!=b[1]&&x!=b[2]) cout<<"No"<<'\n';
            cout<<'\n';
        }
    }
    return 0;
}