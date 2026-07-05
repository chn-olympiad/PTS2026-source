#include <iostream>
#include <cstdio>
#include <vector>
#define N 100010
using namespace std;
int c,n,m;
vector<int> G[N];
int main(void) {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> c >> n;
	if (c==1) {
		int a,b,px;
		cin >> a >> b;
		px=a;
		for (int u,v,i=2;i<n;i++) {
			cin >> u >> v;
			if (u==a||v==a) px=a;
			else px=b;
		}
		cin >> m;
		for (int s,t,ox,oy,r;m--;) {
			cin >> s >> t >> ox >> oy >> r;
			if (s!=px&&t!=px) {
				if (ox==0&&oy==0) {
					if (r==1) cout << "0\n";
					if (r==2) cout << "0\n";
					if (r>=3) cout << "1\n";
				} else if (ox==0&&oy==1) {
					if (r==1) cout << "1\n";
					if (r==2) cout << "2\n";
					if (r>=3) cout << "3\n";
				} else if (ox==1&&oy==0) {
					if (r==1) cout << "1\n";
					if (r==2) cout << "2\n";
					if (r>=3) cout << "3\n";
				} else {
					if (r==1) cout << "3\n";
					if (r==2) cout << "7\n";
					if (r>=3) cout << "9\n";
				}
			} else if (s!=px&&t==px) {
				if (ox==0&&oy==0) {
					if (r==1) cout << "0\n";
					if (r==2) cout << "1\n";
					if (r>=3) cout << "1\n";
				} else if (ox==0&&oy==1) {
					if (r==1) cout << "1\n";
					if (r==2) cout << "2\n";
					if (r>=3) cout << "2\n";
				} else if (ox==1&&oy==0) {
					if (r==1) cout << "1\n";
					if (r==2) cout << "2\n";
					if (r>=3) cout << "2\n";
				} else {
					if (r==1) cout << "2\n";
					if (r==2) cout << "4\n";
					if (r>=3) cout << "4\n";
				}
			} else if (s==px&&t!=px) {
				if (ox==0&&oy==0) {
					if (r==1) cout << "0\n";
					if (r==2) cout << "1\n";
					if (r>=3) cout << "1\n";
				} else if (ox==0&&oy==1) {
					if (r==1) cout << "1\n";
					if (r==2) cout << "2\n";
					if (r>=3) cout << "2\n";
				} else if (ox==1&&oy==0) {
					if (r==1) cout << "1\n";
					if (r==2) cout << "2\n";
					if (r>=3) cout << "2\n";
				} else {
					if (r==1) cout << "2\n";
					if (r==2) cout << "4\n";
					if (r>=3) cout << "4\n";
				}
			} else if (s==px&&t==px) {
				cout << "1\n";
			}
		}
	}
	return 0;
}
