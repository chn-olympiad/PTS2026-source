#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=2005;
int C,T,n,m,a[N],b[N],c[N];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>C>>T;
    while(T--){
        cin>>n>>m;
        if(n<m){
            cout<<"No\n"; continue;
        }
        if(n<=16){
            int L=100,R=100+n-1; bool ok=0;
            for(int i=L;i<=R;i++){
                cin>>a[i];
            }
            for(int i=1;i<=m;i++) cin>>b[i];
            for(int i=0;i<(1ll<<(n-m));i++){
                L=100,R=100+n-1;
                for(int j=L;j<=R;j++) c[j]=a[j];
                for(int j=1;j<=n-m;j++){
                    if((i>>(j-1))&1){
                        L--; c[L]=c[R]^c[R-1]; R-=2;
                    }
                    else{
                        R++; c[R]=c[L]^c[L+1]; L+=2;
                    }
                }
                int pos=0,flag=1;
                for(int j=L;j<=R;j++){
                    ++pos;
                    if(c[j]!=b[pos]) flag=0;
                }
                if(flag){
                    ok=1; cout<<"Yes\n";
                    for(int j=0;j<n-m;j++){
                        if((i>>j)&1) cout<<2<<" ";
                        else cout<<1<<" ";
                    }
                    cout<<"\n";
                    break;
                }
            }
            if(!ok) cout<<"No\n";
        }
        else{
            cout<<"No\n";
        }
    }
    return 0;
}