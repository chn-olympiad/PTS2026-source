#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=257;
int n,m;
int A[N],B[N];
int cA[N*3];
inline void slv(){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>A[i];
    for(int i=1;i<=m;i++)cin>>B[i];
    if(n<=16){
        if(n==m){
            for(int i=1;i<=n;i++){
                if(A[i]!=B[i]){
                    cout<<"No"<<endl;
                    return;
                }
            }
            cout<<"Yes"<<endl<<endl;
            return;
        }
        for(int S=0;S<(1<<n-m);S++){
            int l=n+1,r=2*n;
            for(int i=1;i<=n;i++)cA[i+n]=A[i];
            for(int i=0;i<(n-m);i++){
                if(!((S>>i)&1)){
                    int P=cA[l]^cA[l+1];
                    l+=2;
                    r++;cA[r]=P;
                }else{
                    int P=cA[r]^cA[r-1];
                    r-=2;
                    l--;cA[l]=P;
                }
            }
            // cout<<S<<endl;
            // for(int i=l;i<=r;i++)cout<<cA[i]<<" ";
            // cout<<endl;
            bool F=1;
            for(int i=1;i<=m;i++){
                if(B[i]!=cA[i+l-1]){
                    F=0;
                    break;
                }
            }
            if(F){
                cout<<"Yes"<<endl;
                for(int j=0;j<(n-m);j++)cout<<((S>>j)&1)+1<<" ";
                cout<<endl;
                return;
            }
        }
        cout<<"No"<<endl;
        return;
    }
    if(m==1){
        int t=0;
        for(int i=1;i<=n;i++)t^=A[i];
        if(t!=B[1])cout<<"No"<<endl;
        else{
            cout<<"Yes"<<endl;
            for(int i=1;i<n;i++)cout<<1<<" ";
            cout<<endl;
            return;
        }
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;cin>>c>>T;
    if(c<=3){
        while(T--)slv();
    }return 0;
}