#include<bits/stdc++.h>
using namespace std;
auto IN = freopen("night.in", "r", stdin);
auto OUT = freopen("night.out", "w", stdout);
int mread(){
    int x = 0, f = 1;
    char c = getchar();
    while(c < '0' || c > '9'){
        if(c == '-'){
            f = -1;
        }
        c = getchar();
    }
    while(c >= '0' && c <= '9'){
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * f;
}
const int N = 255;
int SID = mread(), t = mread(), n, m, a[N], b[N];
int main(){
    while(t --){
        n = mread(), m = mread();
        for(int i = 1; i <= n; i ++){
            a[i] = mread();
        }
        for(int i = 1; i <= m; i ++){
            b[i] = mread();
        }
        if(m == 1){
            int tmp = 0;
            for(int i = 1; i <= n; i ++){
                tmp ^= a[i];
            }
            if(tmp == b[1]){
                cout << "Yes\n";
                for(int i = 1; i <= n - m; i ++){
                    cout << "1 ";
                }
                cout << "\n";
            }
            else{
                cout << "No\n";
            }
            continue;
        }
        int ma = 1 << n - m;
        deque<int> Q;
        for(int i = 1; i <= n; i ++){
            Q.push_back(a[i]);
        }
        bool E = false;
        for(int now = 0; now < ma; now ++){
            auto q = Q;
            for(int i = 0; i < n - m; i ++){
                if(now >> i & 1){
                    int x = q[0] ^ q[1];
                    q.pop_front(), q.pop_front();
                    q.push_back(x);
                }
                else{
                    int x = q[q.size() - 1] ^ q[q.size() - 2];
                    // printf("--- %d %d %d\n", x, q[q.size() - 1], q[q.size() - 2]);
                    q.pop_back(), q.pop_back();
                    q.push_front(x);
                }
            }
            bool e = true;
            for(int i = 1; i <= m; i ++){
                // printf("*** %d %d %d %d\n", now, i, b[i], q[i - 1]);
                e &= (b[i] == q[i - 1]);
            }
            if(e){
                E = true;
                cout << "Yes\n";
                for(int i = 0; i < n - m; i ++){
                    if(now >> i & 1){
                        cout << "1 ";
                    }
                    else{
                        cout << "2 ";
                    }
                }
                cout << "\n";
                break;
            }
        }
        if(!E){
            cout << "No\n";
        }
    }
    return 0;
}