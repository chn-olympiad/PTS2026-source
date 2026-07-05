#include <bits/stdc++.h>
using namespace std;
#define I return
#define love 0
#define Sasuke ;
#define forever ;
#define ios cin.tie(0),cout.tie(0);
const int N = 1e5 + 10;
int c,n,m,t;
int a[N],b[N];
bool check(vector<int> v) {
	deque<int> d;
	for(int i = 1; i <= n; i++) d.push_back(a[i]);
	for(int i = 0; i < v.size(); i++) {
		if(v[i] == 1) {
			int a = d.front(),b = 0;
			d.pop_front();
			b = d.front();
			d.pop_front();
			d.push_back(a ^ b);

		} else {
			int a = d.back(),b = 0;
			d.pop_back();
			b = d.back();
			d.pop_back();
			d.push_front(a ^ b);
		}
		
	}
	int id = 1;
	while(!d.empty() && id <= m) {	
		if(b[id] != d.front()) return false;
		id++;
		d.pop_front();
	}
	return true;
}
int main() {
   freopen("night.in","r",stdin);
   freopen("night.out","w",stdout);
   ios
   cin >> c >> t;
   while(t--) {
	   cin >> n >> m;
	     for(int i = 1;i <= n; i++) cin >> a[i];
	     for(int i = 1; i <= m; i++) cin >> b[i];
	     if(c <= 2) {
	     int cnt = n - m,f = 0;
	     if(n == m) {
			 int k = 1;
			for(int i = 1; i <= n; i++) 
			if(a[i] != b[i]) 
			k = 0;
			if(k) cout << "Yes" << '\n' << '\n';
			else cout << "No" << '\n';
			continue; 
		 }
	     for(int i = 0; i < (1 << cnt); i++) {
			 vector<int> v;
			 for(int j = 1; j <= cnt; j++) 
			    if(1 << (j - 1) & i) v.push_back(1);
			    else v.push_back(2);
			 if(check(v)) {
				 cout << "Yes" << '\n';
				 for(int j = 0; j < v.size(); j++) cout << v[j] << ' ';
				 cout << '\n';
				 f = 1;
				 break;
			 }
		 }
		 if(f == 0) cout << "No" << '\n';
	 }else {
		 cout << "Yes" << '\n';
		 for(int i = 1; i <= n - m; i++) cout << 1 << " ";
		 cout << '\n';
	 }
   }
 
   I love Sasuke forever
}
/*
 1 1
 3 2
3 4 2
6 3 */
