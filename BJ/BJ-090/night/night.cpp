#include<bits/stdc++.h>
using namespace std;
constexpr int N=257;
int id,T,n,m,a[N],b[N],s[N];
bool check1(){
    int sx=0;
    for(int i=n;i;i--)sx^=a[i];
    for(int i=m;i;i--)sx^=b[i];
    return sx;
}
bool check2(){
    for(int i=n;i;i--)
        if(a[i]!=b[i])return 0;
    return 1;
}
bool check3(){
    bool p;
    for(int i=0;i<(n-m)*2+1;i++){
        for(int j=0;j<n-m+1;j++){
            p=1;
            for(int k=1;k<=m*2-n;k++)
                if(a[i+j]!=b[j]){
                    p=0;
                    break;
                }
            if(p)return 1;
        }
    }
    return 0;
}
void solve4(){
    for(int i=1;i<=n;i++){
        s[i]=s[i-1]^a[i];
    }
    for(int i=1;i<=n;i++){
        for(int j=i;j<=n;j++){
            int l=i-1,r=n-j;
            if(l==r)continue;
            if(s[l]^s[j]==b[2]){
                if(!(l==3&&r<=1||l==2&&r==1)){
                    cout<<"Yes\n";
                    for(i=n-m;i;i--)cout<<"1 ";
                    cout<<'\n';
                    return;
                }
            }
            else if(s[l]^s[j]==b[1]){
                if(!(l<=1&&r==3||l==1&&r==2)){
                    cout<<"Yes\n";
                    for(i=n-m;i;i--)cout<<"1 ";
                    cout<<'\n';
                    return;
                }
            }
        }
    }
    cout<<"No\n";
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>id>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(check1()){
            cout<<"No\n";
            continue;
        }
        if(m==1){
            cout<<"Yes\n";
            for(int i=n;--i;)cout<<"1 ";
            cout<<'\n';
            continue;
        }
        if(n==m){
            cout<<(check2()?"Yes\n\n":"No\n");
            continue;
        }
        if(m*2>n){
            if(!check3()){
                cout<<"No\n";
                continue;
            }
        }
        if(m==2){
            solve4();
            continue;
        }
        cout<<"Yes\n";
        for(int i=n-m;i--;)cout<<"1 ";
        cout<<'\n';
    }
    return 0;
}