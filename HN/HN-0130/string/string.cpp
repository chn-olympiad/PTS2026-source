#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5 , inf = 0x3f3f3f3f;
string sta[N];
int top;
int check(string s) {
    int h1 = 0 , h2 = 0;
    for(int i = 0 ; i < s.size() ; i ++) {
        if(s[i] == '0') h1 = 1;
        else h2 = 1;
    }
    if(h1 && !h2) return 1;
    else if(!h1 && h2) return 2;
    else return 3;
}
int c(int x , int y) {
    int mid = (x + 1) >> 1;
    if(mid >= y) return (1 + y) * y / 2;
    else {
        int h = (1 + mid) * mid / 2;
        for(int i = mid + 1 ; i <= y ; i ++) h += i - (i - mid) + (i - mid - (x & 1));
        return h;
    }
}
void solve() {
    int n , k , fl = 0;
    cin >> n >> k;
    string s , ans = "";
    cin >> s;
    int ns = check(s) , now = 0;
    for(int i = 1 ; i < n ; i ++) now += n - i + 1;
    if(ns == 1) {
        if(now == k) {
            cout << s << '\n';
            return;
        }
        k -= now;
        int m = n;
        while(k - (n - 1) >= 0) k -= (n - 1) , m ++;
        if(k >= 0) {
            int zc = (n - 1) - k;
            if(k) m ++;
            while(m --) cout << 0;
            return;
        } else {
            cout << "Impossible\n";
            return;
        }
    } else if(ns == 2) {
        if(now == k) {
            cout << s << '\n';
            return;
        }
        k -= now;
        int m = n;
        while(k - m >= 0) k -= m , m ++;
        if(k >= 0) {
            if(k) m ++;
            m -= n;
            while(m --) cout << 0;
            cout << s << '\n';
            return;
        } else {
            cout << "Impossible\n";
            return;
        }
    }
    if(n <= 15) {
        if(now == k) {
            cout << s << '\n';
            return;
        }
        while(k > 0) cout << 0 , k -= now;
        cout << s << '\n';
        return;
    }
    if(!fl) {
        cout << "Impossible\n";
        return;
    }
    cout << ans << '\n';
}
int main() {
    //ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    freopen("string.in" , "r" , stdin);
    freopen("string.out" , "w" , stdout);
    int c , t;
    cin >> c >> t;

    while(t --) solve();
    return 0;
}
