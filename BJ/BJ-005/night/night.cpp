#include <iostream>
using namespace std;
const int MAXN = 255;
int C,T,n,m,a[MAXN],b[MAXN];
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> C >> T;
    while(T--){
        cin >> n >> m;
        for(int i = 1;i <= n;i++){
            cin >> a[i];
        }
        for(int i = 1;i <= m;i++){
            cin >> b[i];
        }
        if(C == 3){
            int sum = 0;
            for(int i = 1;i <= n;i++){
                sum ^= a[i];
            }
            if(b[1] == sum){
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i++){
                    cout << "1 ";
                }
                cout << '\n';
            }
            else{
                cout << "No\n";
            }
        }
    }
    return 0;
}
