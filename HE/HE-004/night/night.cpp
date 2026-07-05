#include<bits/stdc++.h>

using namespace std;

const int N = 600;
int n , m , tot;
int a[N] , b[N] , c[N];
bool check(int l , int r) {
	while(max(l , r) > 1) {
		r += l / 2; l %= 2;
		swap(l , r);
	}
	return ((l + r) == 1);
}
vector<int> ans;

signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int id , T; cin >> id >> T;
//	cout << T << "\n";//
	while(T --) {
		cin >> n >> m;
//		cout << n << " "<< m << "\n";
		int s1 = 0 , s2 = 0;
		for(int i = 1;i <= n;i ++) cin >> a[i] , s1 ^= a[i];
		for(int i = 1;i <= m;i ++) cin >> b[i] , s2 ^= b[i];
		
//		for(int i = 1;i <= n;i ++) cout << a[i] << " "; cout << "\n";//
//		for(int i = 1;i <= m;i ++) cout << b[i] << " "; cout << "\n";//
		
		if(s1 != s2) { cout << "No\n"; continue; }
		if(n == m) {
			bool f1 = 1;
			for(int i = 1;i <= n;i ++) if(a[i] != b[i]) f1 = 0;
			if(f1) cout << "Yes\n\n";
			else cout << "No\n";
			continue;
		}
		if(m == 1) {
			cout << "Yes\n";
			for(int i = 1;i < n;i ++) cout << 1 << " ";
			cout << "\n";
			continue;
		}
		if(n <= 16) {
			int ok = 0;
			for(int i = 0;i < (1 << (n - m)) && !ok;i ++) {
				deque<int> q;
				for(int j = 1;j <= n;j ++) q.push_back(a[j]);
				for(int j = 0;j < (n - m);j ++) 
					if((i >> j) & 1) {
						int a1 = q.back(); q.pop_back();
						int a2 = q.back(); q.pop_back();
						q.push_front(a1 ^ a2);
					}
					else {
						int a1 = q.front(); q.pop_front();
						int a2 = q.front(); q.pop_front();
						q.push_back(a1 ^ a2);
					}
				tot = 0;
				while(!q.empty()) {
					c[++ tot] = q.front() , q.pop_front();
				}
				bool f1 = 1;
				for(int j = 1;j <= m;j ++) if(c[j] != b[j]) { f1 = 0; break; }
				if(f1) ok = i + 1;
			}
			if(ok) {
				ok --;
				cout << "Yes\n";
				for(int i = 0;i < (n - m);i ++)
					cout << ((ok >> i) & 1) + 1 << " ";
				cout << "\n";
			}
			else cout << "No\n";
			continue;
		}
		if(m == 2) {
			bool f1 = 0;
			for(int i = 1;i <= n;i ++) c[i] = (c[i - 1] ^ a[i]);
			for(int l = 1;l <= n && !f1;l ++)
				for(int r = l;r <= n && !f1;r ++) {
					if(l == 1 && r == n) continue;
					if((c[r] ^ c[l - 1]) == b[1] || (c[r] ^ c[l - 1]) == b[2]) {
//						if(check(l - 1 , r) && check(0 , r - l + 1)) {
							deque<int> q;
							for(int i = 1;i <= n;i ++)
								if(i >= l && i <= r) q.push_back(1);
								else q.push_back(0);
							ans.clear();
							for(int i = n;i > m;i --) {
								if(q[0] == q[1]) {
									ans.push_back(1);
									q.push_back(q[0]);
									q.pop_front(); q.pop_front();
								}
								else if(q[i - 1] == q[i - 2]){
									ans.push_back(2);
									q.push_front(q[i - 1]);
									q.pop_back(); q.pop_back();
								}
								else break;
							}
							if(q.size() != 2) continue;
							int op = ((c[r] ^ c[l - 1]) == b[1]);
							if(op == q[0]) f1 = 1;
//						}
					}
				}
			if(!f1) cout << "No\n";
			else {
				cout << "Yes\n";
				for(auto x : ans) cout << x << " "; cout <<"\n";
			}
			continue;
		}
	} 
	return 0;
} 
