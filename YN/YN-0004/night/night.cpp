#include <bits/stdc++.h>
using namespace std;
int C,t,n,m,a[255],b[255],c[755],s;
bool bb,tb;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    std::ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>C>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)
            cin>>a[i];
        for(int i=1;i<=m;i++)
            cin>>b[i];
        if(C==3){
            s=0;
            for(int i=1;i<=n;i++)
                s^=a[i];
            if(s==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<n;i++)
                    cout<<1<<" ";
                cout<<endl;
            }
            else
                cout<<"No"<<endl;
            continue;
        }
        if(n==m){
            bb=1;
            for(int i=1;i<=n;i++)
                if(a[i]!=b[i]){
                    bb=0;
                    break;
                }
            if(bb)
                cout<<"Yes"<<endl<<endl;
            else
                cout<<"No"<<endl;
            continue;
        }
        tb=0;
        for(int S=0;S<(1<<n-m);S++){
            int l=251,r=250+n;
            for(int i=1;i<=n;i++)
                c[i+250]=a[i];
            for(int i=0;i<n-m;i++){
                if(S&(1<<i))
                    c[++r]=c[l]^c[l+1],l+=2;
                else
                    c[--l]=c[r]^c[r-1],r-=2;
            }
            bb=1;
            for(int i=l;i<=r;i++)
                if(c[i]!=b[i-l+1]){
                    bb=0;
                    break;
                }
            if(bb){
                tb=1;
                cout<<"Yes"<<endl;
                for(int i=0;i<n-m;i++){
                    if(S&(1<<i))
                        cout<<1<<" ";
                    else
                        cout<<2<<" ";
                }
                cout<<endl;
                break;
            }
        }
        if(tb==0)
            cout<<"No"<<endl;
    }
    return 0;
}
