#include<bits/stdc++.h>
using namespace std;
int a[5003],b[5003];
int n,m;
bool check(){
    for(int i=1;i<=n;i++){
        if(i<=3&&a[i]!=1)return 0;
        if(i>3&&a[i]%2)return 0;
    }
    for(int i=1;i<=m;i++){
        if(i<=3&&b[i]!=1)return 0;
        if(i>3&&b[i]%2)return 0;
    }
    return 1;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(m==1){
            int rc=0;
            for(int i=1;i<=n;i++)rc^=a[i];
            if(rc!=b[1]){
                cout<<"No\n";
            }else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<"1 ";
                cout<<'\n';
            }
        }else if(n-m<=16){
            list<int>p,q;
            for(int i=1;i<=n;i++)p.push_back(a[i]);
            for(int i=1;i<=m;i++)q.push_back(b[i]);
            for(int i=0;i<(1ll<<n-m);i++){
                auto aa=p;
                for(int j=0;j<n-m;j++){
                    if((i>>j)%2==0){
                        int x=aa.front();aa.pop_front();
                        int y=aa.front();aa.pop_front();
                        aa.push_back(x^y);
                    }else{
                        int x=aa.back();aa.pop_back();
                        int y=aa.back();aa.pop_back();
                        aa.push_front(x^y);
                    }
                }
                if(aa==q){
                    cout<<"Yes\n";
                    for(int j=0;j<n-m;j++){
                        cout<<((i>>j)%2)+1<<' ';
                    }
                    cout<<'\n';
                    goto ez;
                }
            }
            cout<<"No\n";
            ez:;
        }else if(check()){
            if((n-m)%2){
                cout<<"No\n";
                continue;
            }
            for(int i=1;i<m;i++){
                if(a[i]!=b[i]){
                    cout<<"No\n";
                    continue;
                }
            }
            int s=0;
            for(int i=m;i<=n;i++){
                s^=a[i];
            }
            if(s!=b[m]){
                cout<<"No\n";
            }else{
                cout<<"Yes\n";
                for(int i=1;i<=(n-m)/2;i++){
                    cout<<"2 1 ";
                }
                cout<<'\n';
            }
        }else{
            cout<<"No\n";
        }
    }
}