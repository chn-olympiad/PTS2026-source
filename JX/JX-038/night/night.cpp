#include<bits/stdc++.h>
#define ll long long
using namespace std;

int czz,t,n,m;
ll a[300];
ll b[300];
ll c[900];

ll ksm(int a,int n){
    ll x=a,r=1;
    while(n>0){
        if(n&1){
            r*=x;
        }
        n=n>>1;
        x=x*x;
    }
    return x;
}

bool check(ll fn){
    for(int i=0;i<n;i++){
        c[i+300]=a[i];
    }
    int zc=300,zd=n+300;
    for(int i=0;i<n-m;i++){
        if(fn&1){ // 1
            c[zd]=c[zc]^c[zc+1];
            c[zc]=-1;
            c[zc+1]=-1;
            zc=zc+2;
            zd+=1;
        }else{ // 2
            c[zc-1]=c[zd-1]^c[zd-2];
            c[zd-1]=-1;
            c[zd-2]=-1;
            zd=zd-2;
            zc-=1;
        }
        fn=fn>>1;
    }
    for(int i=0;i<m;i++){
        if(c[zc+i]!=b[i])return false;
    }
    return true;
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>czz>>t;
    while(t--){
        cin>>n>>m;
        memset(a,0,sizeof(a));
        memset(b,0,sizeof(b));
        for(int i=0;i<n;i++){
            cin>>a[i];
        }
        for(int i=0;i<m;i++){
            cin>>b[i];
        }
        bool isyes=false;
        if(n==m){
            isyes=true;
            for(int i=0;i<n;i++){
                if(a[i]!=b[i]){
                    break;
                    isyes=false;
                }
            }
            if(isyes){
                cout << "Yes" << endl;
                cout << endl;
            }else{
                cout << "No" << endl;
            }
            continue;
        }
        if(n-m>20){
            cout << "No" << endl;
            continue;
        }
        
        for(ll i=0;i<ksm(2,n-m);i++){
            if(check(i)){
                isyes=true;
                cout << "Yes" << endl;
                for(int j=0;j<n-m;j++){
                    if(i&1){
                        cout << 1;
                    }else{
                        cout << 2;
                    }
                    cout<< " ";
                    i=i>>1;
                }
                cout<<endl;
                break;
            }
        }
        if(!isyes){
            cout << "No" << endl;
        }
    }
    return 0;
}