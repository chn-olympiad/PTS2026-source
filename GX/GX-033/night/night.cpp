#include<bits/stdc++.h>
using namespace std;
const int N=250;
int cid,tt,n,m,a[N+5],b[N+5],f[N+5][N+5];
int q[N+5],l,r;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>cid>>tt;
    for(int o=1;o<=tt;o++){
        cin>>n>>m; int jud=0;
        for(int i=1;i<=n;i++) cin>>a[i],jud^=a[i];
        for(int i=1;i<=m;i++) cin>>b[i],jud^=b[i];
        if(jud){cout<<"No\n"; continue;}
        if(m==1){
            cout<<"Yes\n";
            for(int i=1;i<n;i++) cout<<1<<" ";
            cout<<"\n"; continue;
        }
        if(n<=16){
            for(int S=0;S<(1<<(n-m));S++){
                l=n+1,r=n+n; for(int i=1;i<=n;i++) q[n+i]=a[i];
                for(int i=0;i<n-m;i++){
                    if((S>>i)&1) q[l-1]=q[r]^q[r-1],l--,r-=2;
                    else q[r+1]=q[l]^q[l+1],r++,l+=2;
                }
                int jud=1;
                for(int i=1;i<=m;i++) jud&=(q[l+i-1]==b[i]);
                if(jud){
                    cout<<"Yes\n";
                    for(int i=0;i<n-m;i++) cout<<((S>>i)&1)+1<<" ";
                    cout<<"\n"; break;
                }
                if(S==(1<<(n-m))-1) cout<<"No\n";
            }
            continue;
        }
        f[n+1][m+1]=n+3;
        for(int i=n;i>=4;i--){
            for(int j=m;j>=4;j--){
                int sum=0; f[i][j]=0;
                for(int k=i;k<=n;k++){
                    sum^=a[k]; if((k-i+1)%3!=1) continue;
                    if(f[k+1][j+1]==k+2&&k!=i) continue;
                    if(sum==b[j]&&f[k+1][j+1]>0) f[i][j]=k+1;
                }
            }
        }
        if(f[4][4]==0){cout<<"No\n"; continue;}
        cout<<"Yes\n"; stack<int> s; int cnt=0;
        for(int i=4,j=4;i<=n;i=f[i][j],j++) s.push(f[i][j]-i);
        while(s.size()){
            int pos=s.top(); s.pop();
            if(pos==1) continue;
            while(pos>4) cout<<2<<" "<<2<<" "<<1<<" ",pos-=3;
            cout<<2<<" "<<2<<" ",cnt++;
        }
        while(cnt--) cout<<1<<" "; cout<<"\n";
    }
    return 0;
}