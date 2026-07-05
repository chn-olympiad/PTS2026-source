#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[259],b[259],cnt;
deque <int> q,d,s;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin.tie(0)->ios::sync_with_stdio(0);
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        if(c == 3){
            for(int i = 1;i <= n;i++){
                cin >> a[i];
            }
            for(int i = 1;i <= m;i++){
                cin >> b[i];
            }
            cnt = 0;
            for(int i = 1;i <= n;i++){
                cnt ^= a[i];
            }
            if(cnt == b[1]){
                cout << "Yes\n";
                for(int i = 1;i < n;i++){
                    cout << 2 << ' ';
                }
                cout << '\n';
            }
            else{
                cout << "No\n";
            }
        }
        else{
            d.clear();q.clear();s.clear();
            for(int i = 1;i <= n;i++){
                cin >> a[i];
                d.push_back(a[i]);
            }
            for(int i = 1;i <= m;i++){
                cin >> b[i];
                s.push_back(b[i]);
            }
            if(d == s){
                cout << "Yes\n\n";
                continue;;
            }
            for(int i = 0;i < (1 << (n - m));i++){
                q = d;
                for(int j = 0;j < n - m;j++){
                    if(((i >> j) & 1) == 0){
                        int x = q.front();q.pop_front();
                        int y = q.front();q.pop_front();
                        q.push_back(x ^ y);
                        // cout << x << ' ' << y << ' ' << (x ^ y) << '\n';
                    }
                    else{
                        int x = q.back();q.pop_back();
                        int y = q.back();q.pop_back();
                        q.push_front(x ^ y);
                        // cout << x << ' ' << y << ' ' << (x ^ y) << '\n';
                    }
                }
                if(q == s){
                    cout << "Yes\n";
                    for(int j = 0;j < n - m;j++){
                        cout << ((i >> j) & 1) + 1 << ' ';
                    }
                    cout << '\n';
                    break;
                }
                // for(auto u : q){
                //     cout << u << ' ';
                // }
            }
            if(q != s){
                cout << "No\n";
            }
        }
    }
    return 0;
}
//竟然你都看到这里了，那我要告诉你一个“惊喜” 
//没有惊喜了，8+0+12 
//希望D2考好点 
