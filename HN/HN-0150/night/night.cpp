#include<bits/stdc++.h>
using namespace std;
const int N=755;
int c,t,n,m,a[N],b[N],d[N];
bool f;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1){
            int s=0;
            for(int i=1;i<=n;i++){
                s^=a[i];
            }
            if(b[1]==s){
                cout<<"Yes\n";
                for(int i=1;i<n;i++) cout<<"1 ";
                cout<<'\n';
            }
            else cout<<"No\n";
            continue;
        }
        if(c<=2){
            f=0;
            for(int i=0;i<(1<<(n-m));i++){
                for(int j=n+1;j<=2*n;j++){
                    d[j]=a[j-n];
                }
                int l=n+1,r=2*n;
                for(int j=1;j<=n-m;j++){
                    if(((i>>j-1)&1)==0){
                        d[r+1]=d[l]^d[l+1];
                        l+=2,r++;
                    }
                    else{
                        d[l-1]=d[r]^d[r-1];
                        l--;
                        r-=2;
                    }
                }
                bool p=1;
                for(int j=l;j<=r;j++){
                    if(d[j]!=b[j-l+1]) p=0;
                }
                if(p==1){
                    f=1;
                    cout<<"Yes\n";
                    for(int j=1;j<=n-m;j++){
                        cout<<((i>>j-1)&1)+1<<' ';
                    }
                    cout<<'\n';
                    break;
                }
            }
            if(f==0) cout<<"No\n";
        }
        else{
            for(int i=n+1;i<=2*n;i++){
                d[i]=a[i-n];
            }
            int l=n+1,r=2*n;
            for(int i=1;i<=n-m;i++){
                if(i%2==0){
                    d[r+1]=d[l]^d[l+1];
                    l+=2,r++;
                }
                else{
                    d[l-1]=d[r]^d[r-1];
                    l--;
                    r-=2;
                }
            }
            f=1;
            for(int i=l;i<=r;i++){
                if(d[i]!=b[i-l+1]) f=0;
            }
            if(f==0) cout<<"No\n";
            else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<i%2+1<<' ';
                }
                cout<<'\n';
            }
        }
    }
    return 0;
}
