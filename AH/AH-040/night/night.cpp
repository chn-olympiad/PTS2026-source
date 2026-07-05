#include <bits/stdc++.h>
#define int long long
#define fi first
#define se second
using namespace std;

const int N = 2e3 + 10;

int n,a[N],b[N],m,q[N],l,r;


void solve1(){
    for(int i = 0;i < (1 << (n - m));i ++){
        for(int j = 1;j <= n;j ++) q[j + n] = a[j];
        l = n + 1,r = 2 * n;
        for(int j = 0;j < n - m;j ++){
            if(((i >> j) & 1) == 0){
                q[++r] = (q[l] ^ q[l + 1]);l += 2;
            }else{
                q[--l] = (q[r] ^ q[r - 1]);r -= 2;
            }
        }
        int flag = 0;
        for(int k = 1,j = l;k <= m;k ++,j ++) if(q[j] != b[k]) flag = 1;
        if(!flag){
                cout << "Yes\n";
            for(int j = 0;j < n - m;j ++){
                cout << ((i >> j) & 1) + 1 << ' ';
            }cout << '\n';return;
        }
    }
    cout << "No\n";
}

/*int calc(int l,int r){
    while(l >= 2 || r >= 2){
        if(l >= 2) r += l / 2,l %= 2;
        else l = r / 2,r %= 2;
    }
    if(l == 0) return 0;
    else if(r == 0) return 1;
    else return 2;
}

void print(int l,int r){
    while(l >= 2 || r >= 2){
        if(l >= 2) {
                for(int i = 1;i <= l / 2;i ++) cout << 1 << ' ';
                r += l / 2,l %= 2;

        }
        else{
                for(int i = 1;i <= r / 2;i ++) cout << 2 << ' ';
            l = r / 2,r %= 2;
        }
    }cout << "\n";
}

void solve2(){
    int sum = 0;
    for(int i = 1;i <= n;i ++) sum ^= a[i];
    if(sum != (b[1] ^ b[2])){
        cout << "No\n";return;
    }
    int flag = 0;
    for(int i = 1;i <= n;i ++){
        if(a[i] == b[1]) flag = 1;
    }
    if(flag){
        for(int i = 1;i < n;i ++){
            if(a[i] == b[1] && calc(i - 1,n - i) == 0){
                    cout << "Yes\n";
                print(i - 1,n - i);return;
            }
        }
    }
    flag = 0;
    for(int i = 1;i <= n;i ++){
        if(a[i] == b[2]) flag = 1;
    }
    if(flag){
        for(int i = 2;i <= n;i ++){
            if(a[i] == b[2] && calc(i - 1,n - i) == 1){
                    cout << "Yes\n";
                print(i - 1,n - i);return;
            }
        }
    }
    cout << "No\n";
}*/

signed main(){

    ios::sync_with_stdio(0);
    cin.tie(0);

    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c,T;cin >> c >> T;
    while(T --){
        cin >> n >> m;
        for(int i = 1;i <= n;i ++) cin >> a[i];
        for(int i = 1;i <= m;i ++) cin >> b[i];
        if(c <= 2) solve1();
        else if(c == 3){
            int sum = 0;
            for(int i = 1;i <= n;i ++) sum ^= a[i];
            if(sum == b[1]){
                    cout << "Yes\n";
                for(int i = 1;i < n;i ++) cout << 1 << ' ';cout << '\n';
            }else cout << "No\n";
        }//else if(c >= 4 && c <= 6) solve2();
    }

    return 0;
}
