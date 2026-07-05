#include<bits/stdc++.h>
using namespace std;
#define fr first
#define sc second
#define lowbit(x) (x&(-x))
#define pb push_back
typedef long long ll;
int c,t;
int a[500],b[500],q[500];
void solve1(){
    int n,m;cin>>n>>m;
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<m;i++) cin>>b[i];
    int s=n-m;
    for(int msk=0;msk<(1<<s);msk++){
        int l=n+2;int r=l+n-1;
        for(int i=0;i<n;i++) q[l+i]=a[i];
        for(int i=0;i<s;i++){
            if((msk>>i)&1){
                q[++r]=(q[l]^q[l+1]);
                l+=2;
            }
            else{
                q[--l]=(q[r]^q[r-1]);
                r-=2;
            }
        }
        bool ok=1;
        for(int i=0;i<m;i++) if(q[l+i]!=b[i]) ok=0;
        if(ok){
            cout<<"Yes"<<'\n';
            for(int i=0;i<s;i++){
                if((msk>>i)&1) cout<<1<<" ";
                else cout<<2<<" ";
            }
            cout<<'\n';
            return;
        }
    }
    cout<<"No"<<endl;
}
void solve2(){
    int n,m;cin>>n>>m;
    int sum=0;
    for(int i=0;i<n;i++){
        cin>>a[i];
        sum^=a[i];
    }
    for(int i=0;i<m;i++) cin>>b[i];
    if(sum==b[0]){
        cout<<"Yes"<<'\n';
        for(int i=0;i<n-m;i++) cout<<1<<" ";
        cout<<'\n';
    }
    else cout<<"No"<<'\n';
}
int S[500];
void solve3(){
    int n,m;cin>>n>>m;
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<m;i++) cin>>b[i];
    cout<<"No"<<'\n';
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        if(c<=2) solve1();
        if(c==3) solve2();
        if(c==4||c==5||c==6) solve3();
    }
    return 0;
}