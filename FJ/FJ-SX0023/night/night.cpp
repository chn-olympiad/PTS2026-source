#include<bits/stdc++.h>
#define int long long
using namespace std;
bool Mbe;
const int N=2e5+10;
int c;

int a[N],b[N];
int tmp[N];

bool check(int n,int m,int k){
    int len=n;
    for(int i=1;i<=n;i++) tmp[i]=a[i];
    for(int i=0;i<n-m;i++){
        if(k&(1<<i)){
            int t=tmp[1]^tmp[2];
            for(int i=3;i<=len;i++){
                tmp[i-2]=tmp[i];
            }
            tmp[len-1]=t; len--;
        }else{
            int t=tmp[len]^tmp[len-1];
            for(int i=len-1;i>=2;i--){
                tmp[i]=tmp[i-1];
            }
            tmp[1]=t; len--;
        }
    }

    for(int i=1;i<=m;i++) if(tmp[i]!=b[i]) return false;
    return true;
}

void fake_main(){
    if(c<=2){
        int n,m; cin>>n>>m;
        //cout<<n<<" "<<m<<"\n";
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];

        for(int i=0;i<(1<<(n-m));i++){
            //cout<<i<<"\n";
            if(check(n,m,i)){
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++){
                    if(i&(1<<j)) cout<<1<<" ";
                    else cout<<2<<" ";
                }
                cout<<"\n";
                return;
            }
        }

        cout<<"No\n";
        return;
    }
    else if(c==3){
        int n,m; cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];

        int tmp=0;
        for(int i=1;i<=n;i++) tmp^=a[i];
        for(int i=1;i<=n;i++) tmp^=b[i];
        if(tmp==0){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<1<<" ";
            cout<<"\n";
        }else cout<<"No\n";
    }else if(4<=c&&c<=6){
        int n,m; cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];

        int l=0,r=0;
        for(int i=1;i<=n;i++){
            if(i%2==1) l^=a[i];
            else r^=a[i];
        }
        for(int i=1;i<=n;i++){
            if(i%2==1) l^=b[i];
            else r^=b[i];
        }

        if(l==r){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<1<<" ";
            cout<<"\n";
        }
        else cout<<"No\n";
    }
}

bool Med;
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);
    cerr<<(&Med-&Mbe)/1048576.0<<"MB\n";
    int t; cin>>c>>t;
    while(t--) fake_main();
    cerr<<clock()*1.0/CLOCKS_PER_SEC*1000<<" ms";
}
