#include<bits/stdc++.h>
using namespace std;
int a[251], b[251];
deque<int>dq;
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t, n, m, xor1, xor2;
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        xor1 = xor2 = 0;
        for(int i = 1; i <= n; i++){
            cin >> a[i];
            xor1 ^= a[i];
        }
        for(int i = 1; i <= m; i++){
            cin >> b[i];
            xor2 ^= b[i];
        }
        if(xor1 != xor2){
            cout << "No\n";
            continue;
        }
        if(n <= 16){
            for(int i = 0; i < (1 << (n - m)); i++){
                while(!dq.empty())dq.pop_back();
                for(int j = 1; j <= n; j++)dq.push_back(a[j]);
                for(int j = 0; j < n - m; j++){
                    if(i & (1 << j)){
                        xor1 = dq.front();
                        dq.pop_front();
                        xor2 = dq.front();
                        dq.pop_front();
                        dq.push_back(xor1 ^ xor2);
                    }else{
                        xor1 = dq.back();
                        dq.pop_back();
                        xor2 = dq.back();
                        dq.pop_back();
                        dq.push_front(xor1 ^ xor2);
                    }
                }
                for(int j = 1; j <= m; j++){
                    if(dq.front() != b[j])goto skip;
                    dq.pop_front();
                }
                cout << "Yes\n";
                for(int j = 0; j < n - m; j++){
                    if(i & (1 << j))cout << "1 ";
                    else cout << "2 ";
                }
                cout << "\n";
                goto skip2;
                skip:;
            }
            cout << "No\n";
            skip2:;
        }else{
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++)cout << "1 ";
            cout << "\n";
        }
    }
    return 0;
}
