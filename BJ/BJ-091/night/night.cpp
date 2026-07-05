#include <bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],b[N];
inline int solve() {
	deque<int> q; int mx=(1<<(n-m))-1,x,y;
	for (int sta=0;sta<=mx;sta++) {
		while (!q.empty()) q.pop_back();
		for (int i=1;i<=n;i++) q.push_back(a[i]);
		for (int i=0;i<n-m;i++) {
			if (((sta>>i)&1)) { // 2
				x=q.back(); q.pop_back(); y=q.back(); q.pop_back();
				q.push_front((x^y));
			}
			else { // 1
				x=q.front(); q.pop_front(); y=q.front(); q.pop_front();
				q.push_back((x^y));
			}
		}
		bool flg=1;
		for (int i=1;i<=m;i++) {
			if (q.front()!=b[i]) {flg=0;break;}
			q.pop_front();
		}
		if (flg) return sta;
	}
	return -1;
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int id,T; cin>>id>>T;
	while (T--) {
		cin>>n>>m;
		for (int i=1;i<=n;i++) cin>>a[i];
		for (int i=1;i<=m;i++) cin>>b[i];
		if (id<=2) {
			int res=solve();
			if (res==-1) cout<<"No\n";
			else {
				cout<<"Yes\n";
				for (int i=0;i<n-m;i++) cout<<((res>>i)&1)+1<<" ";
				cout<<"\n";
			}
		}
		else if (id<=3) {
			int res=0;
			for (int i=1;i<=n;i++) res^=a[i];
			if (res==b[1]) {
				cout<<"Yes\n";
				for (int i=1;i<n;i++) cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		else if (id<=6) {
			if (m==n) {
				bool flg=1;
				for (int i=1;i<=n;i++)
					if (a[i]!=b[i]) flg=0;
				if (!flg) cout<<"No\n";
				else cout<<"Yes\n"<<"\n";
				continue;
			}
			int anum=0,bnum=b[1]^b[2];
			for (int i=1;i<=n;i++) anum^=a[i];
			if (anum!=bnum) {cout<<"No\n"; continue;}
			bool flg=0;
			for (int i=2;i<n;i++) {
				for (int j=n+1;j>i+1;j--) {
					int num=0;
					for (int k=1;k<=i;k++) num^=a[k];
					for (int k=n;k>=j;k--) num^=a[k];
					if (num==b[1]||num==b[2]) {flg=1;break;}
				}
			}
			for (int j=n-1;j>1;j--) {
				for (int i=0;i<j-1;i++) {
					int num=0;
					for (int k=1;k<=i;k++) num^=a[k];
					for (int k=n;k>=j;k--) num^=a[k];
					if (num==b[1]||num==b[2]) {flg=1;break;}
				}
			}
			if (flg) {
				cout<<"Yes\n";
				for (int i=1;i<=n-m;i++) cout<<1<<" ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
	}
	return 0;
}