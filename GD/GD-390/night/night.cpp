#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5;
int c,tt;
int n,m,a[N],b[N],p[N*3],h,t;
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>tt;
    while(tt--) {
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        int st=n-m;
        bool lf=1;
        for(int i=0;i<(1<<st);i++) {
            for(int j=1;j<=n;j++) p[j+n]=a[j];
            h=n+1,t=2*n;
            for(int j=1;j<=st;j++) {
                if(i&(1<<(j-1))) {
                    p[++t]=(p[h]^p[h+1]);
                    h+=2;
                } else {
                    p[--h]=(p[t]^p[t-1]);
                    t-=2;
                }
            }
            bool fl=1;
            for(int j=h;j<=t;j++) {
                if(p[j]!=b[j-h+1]) {
                    fl=0;
                    break;
                }
            }
            if(fl) {
                cout<<"Yes"<<endl;
                for(int j=1;j<=st;j++) {
                    if(i&(1<<(j-1))) cout<<"1 ";
                    else cout<<"2 ";
                }
                cout<<endl;
                lf=0;
                break;
            }
        }
        if(lf) cout<<"No"<<endl;
    }
    return 0;
}