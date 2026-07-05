#include <iostream>
#include <cstdio>
#include <deque>
#define N 300
using namespace std;
int c,t,n,m,a[N],b[N],cc[N],tc[N];
bool dp[N][N][2];
bool vs=0;
deque<int> dq;
void dfs(int k) {
	if ((int)dq.size()==m) {
		bool can=1;
		for (int i=1;i<=m;i++) {
			if (dq.front()!=b[i]) can=0;
			dq.push_back(dq.front());
			dq.pop_front();
		}
		if (can) {
			vs=1;
			return;
		}
		return;
	}
	int c1=dq.front();
	dq.pop_front();
	int c2=dq.front();
	dq.pop_front();
	dq.push_back(c1^c2);
	cc[k]=1;
	dfs(k+1);
	dq.pop_back();
	dq.push_front(c2);
	dq.push_front(c1);
	if (vs) return;
	c1=dq.back();
	dq.pop_back();
	c2=dq.back();
	dq.pop_back();
	dq.push_front(c1^c2);
	cc[k]=2;
	dfs(k+1);
	dq.pop_front();
	dq.push_back(c2);
	dq.push_back(c1);
}
int main(void) {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	dp[0][1][1]=1;
	dp[1][0][0]=1;
	for (int k=3;k<=500;k++) {
		for (int i=0;i<=min(250,k);i++) {
			int j=k-i;
			if (i==0) {
				dp[i][j][0]|=dp[i+1][j-2][0];
				dp[i][j][1]|=dp[i+1][j-2][1];
			} else if (j==0) {
				dp[i][j][0]|=dp[i-2][j+1][0];
				dp[i][j][1]|=dp[i-2][j+1][1];
			} else {
				dp[i][j][0]|=(dp[i-2][j+1][0]|dp[i+1][j-2][0]);
				dp[i][j][1]|=(dp[i-2][j+1][1]|dp[i+1][j-2][1]);
			}
		}
	}
	for (;t--;) {
		cin >> n >> m;
		for (int i=1;i<=n;i++) cin >> a[i];
		for (int i=1;i<=m;i++) cin >> b[i];
		if (c==1||c==2) {
			for (int i=1;i<=n;i++) dq.push_back(a[i]);
			vs=0;
			dfs(1);
			for (;!dq.empty();) dq.pop_back();
			if (vs==1) {
				cout << "Yes\n";
				for (int i=1;i<=n-m;i++) cout << cc[i] << " ";
				cout << endl;
			} else cout << "No\n";
		} else if (c==3) {
			int ans=0;
			for (int i=1;i<=n;i++) ans=(ans^a[i]);
			if (ans!=b[1]) {
				cout << "No\n";
			} else {
				for (int i=1;i<=n-m;i++) cout << "1 ";
				cout << endl;
			}
		} else if (c==4) {
			int ps=0;
			for (int i=1;i<=n;i++) ps^=a[i];
			tc[n+1]=0;
			for (int i=n;i>=1;i--) tc[i]=(tc[i+1]^a[i]);
			int vb=0;
			int l=0,r=0,op=0;
			for (int i=1;i<=n;i++) {
				vb^=a[i];
				for (int j=i+2;j<=n;j++) {
					int x=i,y=(n-j+1);
					int aa=tc[j]^vb;
					int bb=ps^aa;
					if (dp[x][y][0]==1&&b[1]==aa&&b[2]==bb) {
						l=i,r=j;
						op=1;
						goto GGG;
					}
					if (dp[x][y][1]==1&&b[1]==bb&&b[2]==aa) {
						l=i,r=j;
						op=2;
						goto GGG;
					}
				}
			}
			GGG:
			if (op==0) cout << "No\n";
			else {
				cout << "Yes\n";
				int x=l;
				int y=n-r+1;
				for (;x+y>1;) {
					if (op==1) {
						if (x>=2&&dp[x-2][y+1][0]==1) {
							x-=2;
							y++;
							cout << "1 ";
						} else if (y>=2&&dp[x+1][y-2][0]==1) {
							x++;
							y-=2;
							cout << "2 ";
						}
					} else {
						if (x>=2&&dp[x-2][y+1][1]==1) {
							x-=2;
							y++;
							cout << "1 ";
						} else if (y>=2&&dp[x+1][y-2][1]==1) {
							x++;
							y-=2;
							cout << "2 ";
						}
					}
				}
				cout << endl;
			}
		}
	}
	return 0;
}
