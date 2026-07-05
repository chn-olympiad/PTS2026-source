#include<bits/stdc++.h>
#define int long long
using namespace std;
int read();
int c,t,n,m,a[300],b[300];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        int s=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            s^=a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
            s^=b[i];
        }
        if(s==0){
            cout<<"Yes"<<endl;
            for(int i=1;i<=n-m;i++)cout<<1<<' ';
            cout<<endl;
        }
        else{
            cout<<"No"<<endl;
        }
    }
    return 0;
}
int read(){
    int ret=0,sg=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')sg=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        ret=ret*10+c-'0';
        c=getchar();
    }
    return ret*sg;
}
