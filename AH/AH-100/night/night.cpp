#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int _c,_t;
    cin>>_c>>_t;

for(int _I = 0; _I < _t; _I ++) {

    int n,m;
    cin>>n>>m;
    vector<int> a(n);
    vector<int> b(m);
    for(int i=0;i<n;i++) {
        cin>>a[i];
    }
    for(int i=0;i<m;i++) {
        cin>>b[i];
    }
    if (n==m) {
        int flag = 1;
        for(int i=0;i<n;i++) {
            if(a[i]!=b[i]) {
                cout<<"No"<<endl;
                flag = 0;
                break;
            }
        }
        if(flag) cout<<"Yes"<<endl<<endl;
    } else {
        long long max_value = 1<<(n-m);

        bool match;
        for(long long operators=0;operators<max_value;operators++) {
            match = true;
            deque<int> dq(a.begin(), a.end());
            for (int i = 0; i < n - m; i++) {
                if (dq.size() < 2) break;
                if ((1 << i) & operators) {
                    int x = dq.front(); dq.pop_front();
                    int y = dq.front(); dq.pop_front();
                    dq.push_back(x ^ y);
                } else {
                    int x = dq.back(); dq.pop_back();
                    int y = dq.back(); dq.pop_back();
                    dq.push_front(x ^ y);
                }
            }


            for (int i = 0; i < m; i++) {
                if (dq.size() != b.size() || dq[i] != b[i]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                cout<<"Yes"<<endl;
                for(int i=0;i<n-m;i++) {
                    if((1 << i) & operators) {
                        cout<<1<<" ";
                    } else cout<<2<<" ";
                }
                cout<<endl;
                break;
            }
        }
        if(!match) cout<<"No"<<endl;
    }

}
    return 0;
}
