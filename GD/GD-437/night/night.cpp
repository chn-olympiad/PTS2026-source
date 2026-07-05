#include<bits/stdc++.h>
using namespace std;
int p[300];
int main(){
    freopen("night.in","r",stdin);freopen("night.out","w",stdout);
    int c,t;cin>>c>>t;
    while(t--){
        int n,m;cin>>n>>m;
        if(m==1){
            int x=0;
            for(int i=1;i<=n;i++){
                int y;cin>>y;
                x^=y;
            }
            int y;cin>>y;
            if(x==y){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1"<<" \n"[i==n-m];
                if(n==1)cout<<"\n";
            }
            else cout<<"No\n";
        }
        else if(m==2){
            for(int i=1;i<=n;i++)cin>>p[i];
            int x;cin>>x;cin>>x;
            bool f=0;
            for(int i=1;i<=n;i++)for(int j=i;j<=n;j++)if((i-1)%3!=(n-j)%3){
                if(f)break;
                int ans=0;
                for(int x=i;x<=j;x++)ans^=p[x];
                if(ans==x){
                    f=1;
                    cout<<"Yes\n";
                    for(int i=1;i<=n-2;i++)cout<<"1 ";//incorrect
                    cout<<'\n';
                    break;
                }
            }
            if(!f)cout<<"No\n";
        }
    }
    return 0;
}