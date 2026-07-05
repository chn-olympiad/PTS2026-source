#include<iostream>
using namespace std;
int a[255],b[255];
int d[755];
int main(){
    ios::sync_with_stdio(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--){
        int n,m;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(c==3){
            int y=0;
            for(int i=1;i<=n;i++){
                y^=a[i];
            }
            if(y==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-1;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }
            else{
                cout<<"No\n";
            }
        }
        else{
            int tar=(1<<(n-m))-1;
            bool suc=0;
            for(int i=0;i<=tar;i++){
                for(int j=1;j<=n;j++){
                    d[j+n]=a[j];
                }
                int l=n+1,r=2*n;
                for(int j=0;j<n-m;j++){
                    if((i>>j)&1){
                        d[++r]=d[l]^d[l+1];
                        l+=2;
                    }
                    else{
                        d[--l]=d[r]^d[r-1];
                        r-=2;
                    }
                }
                bool f=0;
                for(int j=l;j<=r;j++){
                    if(b[j-l+1]!=d[j]){
                        f=1;
                        break;
                    }
                }
                if(!f){
                    suc=1;
                    cout<<"Yes\n";
                    for(int j=0;j<n-m;j++){
                        int u=(i>>j)&1;
                        cout<<2-u<<' ';
                    }
                    cout<<'\n';
                    break;
                }
            }
            if(!suc){
                cout<<"No\n";
            }
        }
    }
    return 0;
}
