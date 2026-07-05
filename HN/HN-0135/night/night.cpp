#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,t;
int n,m;
int a[N],b[N];
int cnt,qi[N];
bool check(int x){
    int l=2*n+1,r=3*n;
    for(int i=1;i<=n;i++) a[i+2*n]=a[i];
    for(int i=0;i<n-m;i++){
        if((x>>i)&1){
            l--;
            a[l]=(a[r]^a[r-1]);
            r-=2;
        }else{
            r++;
            a[r]=(a[l]^a[l+1]);
            l+=2;
        }
    }
    for(int i=1;i<=m;i++) if(a[i+l-1]!=b[i]) return 0;
    return 1;
}
void write(int len,int x){
    if(len<=0){
        cout<<"\n";
        return ;
    }
    cout<<(x&1)+1<<" ";
    write(len-1,x/2);
}
bool check2(int x,int y){
    if(x==0&&y==0) return 1;
    if(x<=1&&y<=1) return 0;
    for(int i=1;i<=y/2;i++) qi[++cnt]=2;
    x+=y/2;
    if(x>=2&&y==1){
        qi[++cnt]=1;
        qi[++cnt]=2;
        x--;
        y=0;
    }
    for(int i=1;i<=x/2;i++) qi[++cnt]=1;
    y+=x/2;
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(n==m){
        for(int i=1;i<=n;i++){
            if(a[i]!=b[i]){
                cout<<"No\n";
                return ;
            }
        }
        cout<<"Yes\n\n";
    }else if(n<=16){
        for(int i=0;i<(1<<(n-m));i++){
            if(check(i)){
                cout<<"Yes\n";
                write(n-m,i);
                return ;
            }
        }
        cout<<"No\n";
    }else if(m<=2){
        int res=1;
        for(int i=1;i<=n;i++) res^=a[i];
        if(m==2){
            for(int i=1;i<=n;i++){
                int d=0;
                for(int j=1;j<=n;j++){
                    d^=a[(i+j-2)%n+1];
                    if(d==b[1]&&(res^d)==b[2]&&i+j-1>n&&j>=3){
                        int x=n-i+1,y=i+j-1-n;
                        cnt=0;
                        if(check2(x,y)){
                            cout<<"Yes\n";
                            for(int k=1;k<=n-2;k++) cout<<qi[k]<<" ";
                            cout<<"\n";
                        }
                    }
                }
            }
            cout<<"No\n";
        }else{
            if(b[1]==res){
                cout<<"Yes\n";
                for(int i=1;i<n;i++) cout<<"1 ";
                cout<<"\n";
            }else cout<<"No\n";
        }
    }else{
        int res=0,res2=0;
         for(int i=1;i<=n;i++) res^=a[i];
         for(int i=1;i<=m;i++) res2^=b[i];
         if(res==res2){
             cout<<"Yes\n";
             for(int i=1;i<=n-m;i++) cout<<"1 ";
             cout<<"\n";
         }else cout<<"No\n";
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--) solve();
}
