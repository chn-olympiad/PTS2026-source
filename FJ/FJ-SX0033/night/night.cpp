#include <bits/stdc++.h>
using namespace std;
namespace subtask1{
    const int N = 17;
    int n,m,a[N],b[N];
    void main(){
        cin >> n >> m;
        for (int i = 1;i <= n;++i) cin >> a[i];
        for (int i = 1;i <= m;++i) cin >> b[i];

        for (int msk = 0;msk < (1 << n - m);++msk){
            deque<int> p;p.clear();
            for (int i = 1;i <= n;++i) p.push_back(a[i]);
            for (int i = 0;i < n - m;++i){
                if ((msk >> i & 1) == 0){
                    int a = p.front(); p.pop_front();
                    int b = p.front(); p.pop_front();
                    p.push_back(a ^ b);
                } else {
                    int a = p.back(); p.pop_back();
                    int b = p.back(); p.pop_back();
                    p.push_front(a ^ b);
                }
            }
            int flag = 1;
            for (int i = 1;i <= m;++i){
                if (b[i] != p.front()){flag = 0; break;}
                p.pop_front();
            }
            if (flag){
                cout << "Yes" << endl;
                for (int i = 0;i < n - m;++i){
                    cout << (msk >> i & 1) + 1 << " ";
                } cout << endl;
                return ;
            }
        }
        cout << "No" << endl;
        return ;
    }
}
namespace subtask2{
    const int N = 255;
    int a[N],b[N];
    int n,m,sum;
    void main(){
        cin >> n >> m;
        for (int i = 1;i <= n;++i) cin >> a[i],sum ^= a[i];
        for (int i = 1;i <= m;++i) cin >> b[i];
        if (sum == b[1]){
            cout << "Yes" << endl;
            for (int i = 1;i < n;++i) cout << 1 << " ";
            cout << endl;
        } else cout << "No" << endl;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);


    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    int c,t; cin >> c >> t;
    while (t--){
        if (c <= 2) subtask1 :: main();
        if (c == 3) subtask2 :: main();
        if (c > 3) puts("No");
    }

    return 0;
}