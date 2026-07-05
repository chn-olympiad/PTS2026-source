#include<bits/stdc++.h>
using namespace std;

int Testid, t, n, m;

void next(string &x) {
    int pos = x.size() - 1;
    while(pos != -1 && x[pos] == '2') x[pos] = '1', pos--;
    if(pos != -1) x[pos] = '2';
}

signed main() {
	
	cin >> Testid >> t;
    while(t--) {
        bool isOK = false;
        cin >> n >> m;
        vector<int> a(n), b(m), o(m);
        for(int i = 1; i <= n; i++) cin >> a[i];
        for(int i = 1; i <= m; i++) cin >> b[i];
        int len = n - m;
        string t(len, '1'), _t(len, '1');
        do {
			o = a
            for(int i = 0; i < len; i++) {
                if(t[i] == '1') {
                    int tmp = o[0] ^ o[1];
                    a.erase(o.begin()), o.erase(o.begin());
                    a.emplace_back(tmp);
                } 
                if(t[i] == '2') {
                    int tmp = a[a.size() - 1] ^ a[a.size() - 2];
                    a.erase(a.end() - 1), a.erase(a.end() - 1);
                    a.insert(a.begin(), tmp);
                    
                }
            }
            bool check = true;
            for(int i = 1; i <= m; i++) {
                if(a[i] != b[i]) {
                    check = false;
                    break;
                }
            }
            if(check) {
                isOK = true;
                cout << "Yes\n" << t << '\n';
                break;
            }
            next(t);
        }while(t != _t);
        if(!isOK) cout << "No\n";
    }
	
	return 0;
}
