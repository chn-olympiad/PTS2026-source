#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define wrong "Impossible"
using namespace std;
int c,T;
ll n,k;
string s,ans;
char pre[3005],nxt[3005];
void work(){
    cin>>n>>k;
    cin>>s;ans=s;
    if(n*(n+1)/2-1>k){
        cout<<wrong<<"\n";
        return ;
    }
    if(n*(n+1)/2-1==k){
        cout<<s<<"\n";
        return ;
    }
    if(c>=4&&c<=6){
        if(n==1)cout<<wrong<<"\n";
        else{
            int op=k/(n-1);
            int res=k-op*(n-1);
        }
        return ;
    }
    else if(c>=7&&c<=12){
        k-=n*(n+1)/2-1;
        if(k<n-1){
            cout<<wrong<<"\n";
            return ;
        }
        if(k==n-1){
            cout<<"1"<<s<<"\n";
            return ;
        }
        if(k%n==0){
            for(int i=1;i<=k/n;i++)cout<<"0";
            cout<<s;
            cout<<"\n";
            return ;
        }
        int op=k/n+1;
        int res=(op*n-k);

    }
    return ;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    while(T--)
        work();
    return 0;
}
