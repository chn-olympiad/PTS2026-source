#include<bits/stdc++.h>
using namespace std;
int n,m,o,t;
const int N = 3e2+10;
int a[N],b[N],q[3*N];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>o>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int j=1;j<=m;j++){
            cin>>b[j];
        }
        if(n==m){
            bool f=1;
            for(int i=1;i<=n;i++){
                f=(a[i]==b[i]);
                if(!f)break;
            }
            if(f==1)cout<<"Yes"<<endl<<endl;
            else cout<<"No"<<endl;
            continue;
        }
        if(o==3){
            int al=0;
            for(int i=1;i<=n;i++)al^=a[i];
            if(al==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n;i++)cout<<1<<" ";
                cout<<endl;
            }else{
                cout<<"No"<<endl;
            }
        }else{
            int ans=-1;
            for(int i=0;i<1<<(n-m);i++){
                int l=n+1,r=n+n;
                bool f=1;
                for(int j=1;j<=n;j++)q[j+n]=a[j];
                for(int j=0;j<n-m;j++){
                    if(i&(1<<j)){
                        int x=q[r]^q[r-1];
                        q[--l]=x;
                        r-=2;
                    }else{
                        int x=q[l]^q[l+1];
                        q[++r]=x;
                        l+=2;
                    }
                }
                for(int j=l;j<=r;j++){
                    if(q[j]!=b[j-l+1]){
                        f=0;
                        break;
                    }
                }
                if(f==1){
                    ans=i;
                    break;
                }
            }
            if(ans==-1){
                cout<<"No"<<endl;
            }else{
                cout<<"Yes"<<endl;
                for(int j=0;j<n-m;j++){
                    if(ans&(1<<j))cout<<2<<" ";
                    else cout<<1<<" ";
                }
                cout<<endl;
            }
        }
    }    
    return 0;
}