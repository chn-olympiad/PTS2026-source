#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+1,mo=998244353;
int c,t,n,k;
char s[N];
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        int cnt=0;
        for(int i=1;i<=n;i++){
            if(s[i-1]=='0')cnt++;
        }
        if(cnt==n){
            if((n+1)*n/2-1>k){
                cout<<"Impossible\n";
            }
            else {
                cout<<s;
                k-=((n+1)*n/2-1);
                while(k!=0){
                    cout<<'1';
                    int cn=1;
                    while(k>cn){
                        k-=cn;
                        cout<<'0';
                        cn++;
                    }
                }
            }
            continue;
        }
        cout<<"Impossible\n";
    }
    return 0;
}