#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1010;
int n, m, a[N], b[N], xa, xb, R[N], C[N];

deque<int> c;

void bf(){
    for(int i = 0; i < (1<<(n-m)); i++){
        for(int j = 1; j <= n; j++) c.push_back(a[j]);
        for(int j = n-m-1; j >= 0; j--){
            if((i>>j)&1){
                int a = c.back();
                c.pop_back();
                int b = c.back();
                c.pop_back();
                c.push_front(a^b);
            } else {
                int a = c.front();
                c.pop_front();
                int b = c.front();
                c.pop_front();
                c.push_back(a^b);
            }
        }
        bool flag = true;
        for(int j = 1; j <= m; j++){
            if(b[j] != c.front()){
                flag = false;
            }
            c.pop_front();
        }
        if(flag){
            cout << "Yes\n";
            for(int j = n-m-1; j >= 0; j--){
                cout << ((i>>j)&1)+1 << " ";
            }
            cout << "\n";
            return;
        }
    }
    cout << "No\n";
}

void ffout(int R1,int R2){
                            while(R1+R2>1){
                                if(R1 > R2){
                                    cout << "1 ";
                                    R1 -= 2;
                                    ++R2;
                                } else {
                                    cout << "2 ";
                                    R2 -= 2;
                                    ++R1;
                                }
                            }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c, t;
    cin >> c >> t;
    while(t--){
        cin >> n >> m;
        xa = xb = 0;
        for(int i = 1; i <= n; i++) cin >> a[i], xa ^= a[i];
        for(int i = 1; i <= m; i++) cin >> b[i], xb ^= b[i];
        if(xa != xb){
            cout << "No\n";
            continue;
        }
        if(c <= 2){
            bf();
            continue;
        }
        if(c <= 3){
            cout << "Yes\n";
            for(int i = 1; i <= n-m; i++) cout << "1 ";
            cout << "\n";
            continue;
        }
        if(c <= 6){
            bool flag = false;
            for(int l = 1; l <= n; l++){
                if(flag) break;
                int now = 0;
                for(int r = l; r <= n; r++){
                    if(flag) break;
                    now ^= a[r];
                    if(now == b[1]){
                        int R = (((l-1)-(n-r))%3+3)%3;
                        int T = (r-l+1)%3;
                        if(R == 1){
                            if(T == 2){
                                int R1 = l-1;
                                int R2 = n-r;
                                int T2 = r-l+1;
                                int T1 = 0;
                                flag = true;
                                cout << "Yes\n";
                                ffout(R1,R2);
                                ffout(T1,T2);
                                cout << "\n";
                                continue;
                            }
                        }
                        if(R == 2){
                            if(T == 1){
                                int R1 = l-1;
                                int R2 = n-r;
                                int T2 = 0;
                                int T1 = r-l+1;
                                flag = true;
                                cout << "Yes\n";
                                ffout(R1,R2);
                                ffout(T1,T2);
                                cout << "\n";
                                continue;
                            }
                        }
                    }
                    if(now == b[2]){
                        int R = (((l-1)-(n-r))%3+3)%3;
                        int T = (r-l+1)%3;
                        if(R == 1){
                            if(T == 1){
                                int R1 = l-1;
                                int R2 = n-r;
                                int T2 = r-l+1;
                                int T1 = 0;
                                flag = true;
                                cout << "Yes\n";
                                ffout(R1,R2);
                                ffout(T1,T2);
                                cout << "\n";
                                continue;
                            }
                        }
                        if(R == 2){
                            if(T == 2){
                                int R1 = l-1;
                                int R2 = n-r;
                                int T2 = 0;
                                int T1 = r-l+1;
                                flag = true;
                                cout << "Yes\n";
                                ffout(R1,R2);
                                ffout(T1,T2);
                                cout << "\n";
                                continue;
                            }
                        }
                    }
                }
            }
            if(!flag) cout << "No\n";
            continue;
        }
        if(c <= 11){
            int now, ax = 0, st;
            R[3] = 3;
            for(int i = 4; i <= m; i++){
                R[i] = i;
                if(a[i] != b[i]){
                    now = i;
                    ax = a[i];
                    st = i;
                    break;
                }
            }
            int c = 0;
            now = st-1;
            for(int i = st; i <= m; i++){
                ax = 0;
                ax ^= a[++now];
                ax ^= a[++now];
                ax ^= a[++now];
                ax ^= a[++now];
                while(now <= n && ax != b[i]){
                    ax ^= a[++now];
                    ax ^= a[++now];
                    ax ^= a[++now];
                }
                R[i] = now;
                C[i] = R[i]-R[i-1];
                if(now > n) break;
            }
            if(now > n){
                cout << "No\n";
                continue;
            }
            cout << "Yes\n";
            for(int i = m; i >= st; i--){
                for(int j = C[i]; j > 4; j -= 3){
                    cout << "2 2 1 ";
                }
                cout << "2 2 ";
            }
            for(int i = m; i >= st; i--){
                cout << "1 ";
            }
            cout << "\n";
        }
    }
}