#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll M = 5009;
ll c, t;
ll n, m;
ll a[M];
ll b[M];
ll xorSum[M];
int main(){
    //cout<<(5^4^8)<<"\n";
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> t;
    
    //cout<<(3^5^6^1^2^8)<<"\n";
    while(t--){
        cin >> n >> m;
        for(ll i = 1; i<=n; i++){
            cin >> a[i];
        }
        for(ll i = 1; i<=m; i++){
            cin >> b[i];
        }
        if(n==m){
            bool flag = 1;
            for(ll i = 1;i<=n;i++){
                if(a[i]!=b[i]){
                    flag = 0; break;
                }
            }
            if(flag){
                cout<<"Yes\n\n";
            }else{
                cout<<"No\n";
            }
            continue;
        }
        if(c==3){
            ll xor_sum = 0;
            for(ll i = 1;i<=n;i++){
                xor_sum = (xor_sum ^ a[i]);
            }
            //cout<<"xor_sum = " << xor_sum<<"\n";
            if(xor_sum==b[1]){
                cout<<"Yes\n";
                for(ll i = 1;i<=n-m;i++){
                    cout<<"1 ";
                }
                cout<<"\n";
            }else{
                cout<<"No\n";
            }
        }
        if(c==4 || c==5 || c==6){
            memset(xorSum,0,sizeof(xorSum));
            for(ll i = 1;i<=n;i++){
                xorSum[i] = (xorSum[i-1] ^ a[i]);
            }
            bool flag = 0;
            for(ll i = 2;i<=n;i++){
                for(ll j = i+2;j<=n+1;j++){
                    ll xor1 = (xorSum[i-1]) ^ (xorSum[n] ^ xorSum[j-1]);
                    ll xor2 = (xorSum[j-1] ^ xorSum[i-1]);
                    if(i==3 && j==5){
                        cout<<"i=3, j=5:\n";
                        cout<<xor1<<" "<<xor2<<"\n";
                    }
                    if((xor1 == b[1] && xor2 == b[2]) || (xor1 == b[2] && xor2 == b[1])){
                        cout<<"i = "<<i<<", j = "<<j<<"\n";
                        flag = 1;
                        break;
                    }
                }
                if(flag){
                    break;
                }
            }
            if(flag){
                cout<<"Yes\n";
                for(ll i = 1;i<=n-m;i++){
                    cout << "1 ";
                    
                }
                cout << "\n";
            }else{
                cout<<"No\n";

            }
        }
    }
    
    return 0;
}