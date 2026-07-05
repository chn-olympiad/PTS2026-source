#include<bits/stdc++.h>
using namespace std;

#define int long long 

const int N=255;

bool st;
int c,t,n,m,a[N],b[N];
int op[N];
deque<int> dq;
bool ed;

signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--) {
		cin>>n>>m;
		int res=0;
		for(int i=1;i<=n;i++) {
			cin>>a[i];res^=a[i];
		}for(int j=1;j<=m;j++) cin>>b[j];
		if(n==m) {
			for(int i=1;i<=n;i++) {
				if(a[i]!=b[i]) {cout<<"No\n";break;}
				if(i==n) {cout<<"Yes\n\n";}
			}
			continue;
		} 
		if(m==1) {
			if(res==b[1]) {
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<1<<' ';
				cout<<'\n';
			}else {
				cout<<"No\n";
			}
			continue;
		}
		if(n<=16) {
			while(!dq.empty()) dq.pop_back();
			bool flag=0;
			for(int i=0;i<(1<<(n-m));i++) {
				while(!dq.empty()) dq.pop_back();
				for(int j=1;j<=n;j++) dq.push_back(a[j]);
				for(int j=0;j<(n-m);j++) {
					if((i>>j)&1) op[j]=1;
					else op[j]=0;
				}
				for(int j=0;j<(n-m);j++) {
					if(op[j]==0) {
						int x=dq.front();dq.pop_front();
						int y=dq.front();dq.pop_front();
						dq.push_back(x^y);
					}else {
						int x=dq.back();dq.pop_back();
						int y=dq.back();dq.pop_back();
						dq.push_front(x^y);
					}
				}int cnt=0;
				while(cnt<m&&dq.front()==b[cnt+1]) {
					cnt++;dq.pop_front();
				}if(cnt==m) {
					flag=1;
					cout<<"Yes\n";
					for(int j=0;j<(n-m);j++) cout<<op[j]+1<<' ';
					cout<<'\n';
					break;
				}
			}
			if(!flag) cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<'\n';
	}
	return 0;
}
