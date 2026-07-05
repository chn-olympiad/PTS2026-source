#include<bits/stdc++.h>
using namespace std;
const int N=500;
int T,C,n,m,a[N],b[N],c[N],d[N];
void work(){

}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>C>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;++i){
            cin>>a[i];
        }
        for(int i=1;i<=m;++i){
            cin>>b[i];
        }
        c[0]=d[n+1]=0;
        for(int i=1;i<=n;++i){
            c[i]=c[i-1]^a[i];
            d[i]=d[i+1]^a[i];
        }
        if(n==m){
            bool flag=1;
            for(int i=1;i<=n;++i){
                if(a[i]!=b[i]){
                    flag=0;
                    break ;
                }
            }
            if(flag){
                cout<<"Yes\n";
            }else{
                cout<<"No\n";
            }
            continue ;
        }
        if(m==1){
            int s=0;
            for(int i=1;i<=n;++i){
                s^=a[i];
            }
            if(s!=b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i){
                    cout<<1<<" ";
                }
                cout<<'\n';
            }else{
                cout<<"No\n";
            }
            continue ;
        }
        cout<<"No\n";
    }

    return 0;
}