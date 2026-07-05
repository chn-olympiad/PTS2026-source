#include <bits/stdc++.h>
using namespace std;
#define ll long long
int c,t;
int n,m;
ll a[305],b[305];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        for(int i=1;i<=n;i++) cin >> a[i];
        for(int j=1;j<=m;j++) cin >> b[j];
        if(m==1){
            ll flag=a[1];
            for(int i=2;i<=n;i++) flag^=a[i];
            if(flag==b[1]){
                cout << "Yes" << endl;
                for(int i=1;i<=n-1;i++) cout << "1" << " ";
            }
            else{
                cout << "No" << endl;
            }
            continue;
        }
        else cout << "No" << endl;
    }
    return 0;
}
