#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int n,m,a[N],b[N],oa,ob;
namespace S1{
    void solve(){
        int s=0;
        for(int i=1;i<=n;i++) s^=a[i];
        if(s==b[1]){
            cout<<"Yes"<<endl;
            for(int i=1;i<n;i++) cout<<1<<" ";
            cout<<endl;
        }
        else cout<<"No"<<endl;
    }
}
namespace S2{
    const int D = 50;
    int c[N];
    void solve(){
        int tmp=1;
        for(int p=0;p<(1<<(n-m));p++){
            for(int i=1;i<=n;i++) c[i+D]=a[i];
            int x=p,l=D+1,r=D+n;
            for(int i=1;i<=n-m;i++,x>>=1){
                if(x&1){
                    c[++r]=c[l]^c[l+1];
                    l+=2;
                }
                else{
                    c[--l]=c[r-1]^c[r];
                    r-=2;
                }
            }
            int tp=1;
            for(int i=1;i<=m;i++){
                if(b[i]!=c[l+i-1]){
                    tp=0;
                    break;
                }
            }
            if(tp){
                tmp=0;
                cout<<"Yes"<<endl;
                int x=p;
                for(int i=1;i<=n-m;i++,x>>=1)
                    cout<<(!(x&1))+1<<" ";
                cout<<endl;
                break;
            }
        }
        if(tmp) cout<<"No"<<endl;
    }
}
namespace S3{
    void solve(){
        int cl=-1,cr=-1;
        for(int l=1;l<=n;l++){
            for(int r=l;r<=n;r++){
                if(l==1&&r==n) continue;
                int s=0;
                for(int i=l;i<=r;i++) s^=a[i];
                if(s!=b[1]&&s!=b[2]) continue;
                int ll=l-1,rr=n-r;
                rr+=ll>>1;
                ll&=1;
                if(ll==1){
                    if(rr==1) continue;
                    rr--;
                    ll=0;
                }
                if(rr%3==0||(n-(r-l+1))%3==0) continue;
                if((s==b[2])^(rr%3-1)^((n-(r-l+1))%3-1)){
                    cl=l; cr=r;
                    break;
                }
            }
            if(cl>0) break;
        }
        if(cl>0){
            cout<<"Yes"<<endl;
            int ll=cl-1,rr=n-cr,ls=n-(cr-cl+1);
            while(ll>=2){
                ll-=2;
                rr++;
                cout<<1<<" ";
            }
            if(ll==1){
                rr--;
                cout<<2<<" "<<1<<" ";
            }
            while(rr>=4){
                rr-=3;
                cout<<2<<" "<<2<<" "<<1<<" ";
            }
            if(rr==2){
                cout<<2<<" ";
                while(ls>=4){
                    ls-=3;
                    cout<<2<<" "<<2<<" "<<1<<" ";
                }
                if(ls==2) cout<<2<<" ";
            }
            else{
                while(ls>=4){
                    ls-=3;
                    cout<<1<<" "<<1<<" "<<2<<" ";
                }
                if(ls==2) cout<<1<<" ";
            }
            cout<<endl;
        }
        else cout<<"No"<<endl;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        oa=ob=0;
        for(int i=1;i<=n;i++) oa^=a[i];
        for(int i=1;i<=m;i++) ob^=b[i];
        if(oa!=ob){
            cout<<"No"<<endl;
            continue;
        }
        if(n<=16) S2::solve();
        else if(C==3) S1::solve();
        else if(C>=4&&C<=6) S3::solve();
        else S2::solve();
    }
    return 0;
}
