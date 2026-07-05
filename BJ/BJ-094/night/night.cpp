#include<bits/stdc++.h>
using namespace std;
long long s1[250];
long long s2[250];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int n,m,c,t;
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        for(int i = 1;i <= n;i++){
            cin >> s1[i];
        }
        for(int i = 1;i <= m;i++){
            cin >> s2[i];
        }
        if(m == 1){
            int sum = 0;
            for(int i = 1;i <= n;i++){
                sum = sum ^ s1[i];
            }
            if(sum == s2[1]){
                cout << "Yes" << endl;
                for(int i = 1;i < n;i++) cout << 1 << " ";
                cout << endl;
            }
            else cout << "No" << endl;
        }
    }
    return 0;
}
