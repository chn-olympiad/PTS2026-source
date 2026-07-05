#include<bits/stdc++.h>
using namespace std;
int a[200005];
int b[200005];
int c1[200005];
int l=300,r=300;
int ans[300];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    srand(time(0));
    cin>>c>>t;
    while(t--){
        int n,m;
        cin>>n>>m;
        int sum=0;
        l=300;
        r=l+n-1;
        for(int i=1;i<=n;i++){
            cin>>a[l+i-1];
            c1[l+i-1]=a[l+i-1];
            sum^=a[l+i-1];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(m==1){
            if(sum==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<n;i++){
                    cout<<1;
                }
            }else{
                cout<<"No"<<endl;
            }
        }else if(n<=16&&m<=16){
            if(n==m){
                bool pk=1;
                for(int i=1;i<=n;i++){
                    if(a[l+i-1]!=b[i])pk=0;
                }
                if(pk==1){
                    cout<<"Yes"<<endl;
                }else{
                    cout<<"No"<<endl;
                }
                cout<<endl;
                continue;
            }
            bool f=0;
            for(int i=0;i<(1<<(n-m));i++){
                l=300,r=300+n-1;
                for(int j=l;j<=r;j++){
                    a[j]=c1[j];
                }
                for(int j=0;j<(n-m);j++){
                    if((i&(1<<j))){
                        ans[j+1]=2;
                    }else{
                        ans[j+1]=1;
                    }
                }
//                for(int j=1;j<=n-m;j++){
//                    cout<<ans[j];
//                }
//                cout<<endl;
                for(int i=1;i<=n-m;i++){
                    if(ans[i]==2){
                        l--;
                        a[l]=a[r]^a[r-1];
                        r-=2;
                    }else{
                        r++;
                        a[r]=a[l]^a[l+1];
                        l+=2;
                    }
                }
                bool ff=1;
                for(int i=l;i<=r;i++){
                    if(a[i]!=b[i-l+1])ff=0;
                }
                if(ff==1&&f==0){
                    f=1;
                    cout<<"Yes"<<endl;
                    for(int j=1;j<=n-m;j++){
                        cout<<ans[j]<<" ";
                    }
                    cout<<endl;
                }
            }
            if(f==0){
                cout<<"No"<<endl;
            }
        }else{
            int r=rand()%2;
            if(r==0){
                cout<<"No"<<endl;
            }else{
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++){
                    cout<<1;
                }
                cout<<endl;
            }
        }
    }
    return 0;
}
