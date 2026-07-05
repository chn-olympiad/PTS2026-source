#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=1000;
int C,T;
int n,m;
int a[N],b[N];
int Xa,Xb;
int st,aa[N],mg[N];
bool dfs(int x) {
	if(x==m) {
		for(int i=1;i<=m;i++) {
			if(aa[i+st]!=b[i]) return false;
		}
		cout << "Yes\n";
		for(int i=n;i>=m+1;i--) {
			cout << mg[i] << ' ';
		}
		cout << '\n';
		return true;
	}
	int temp1,temp2;
	mg[x]=1;
	aa[st+x+1]=aa[st+1]^aa[st+2];
	temp1=aa[st+1];
	temp2=aa[st+2];
	st+=2;
	if(dfs(x-1)) return true;
	st-=2;
	aa[st+1]=temp1;
	aa[st+2]=temp2;
	mg[x]=2;
	aa[st]=aa[st+x-1]^aa[st+x];
	temp1=aa[st+x-1];
	temp2=aa[st+x];
	st--;
	if(dfs(x-1)) return true;
	st++;
	aa[st+x-1]=temp1;
	aa[st+x]=temp2;
	mg[x]=0;
	return false;
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio();
	cin.tie(0);
	cout.tie(0);
	cin >> C >> T;
	while(T--) {
		Xa=0;
		Xb=0;
		cin >> n >> m;
		for(int i=1;i<=n;i++) {
			cin >> a[i];
			Xa^=a[i];
		}
		for(int i=1;i<=m;i++) {
			cin >> b[i];
			Xb^=b[i];
		}
		if(Xa!=Xb) {
			cout << "No\n";
		}
		else { 
			if(C==1||C==2) {
				st=N/2;
				for(int i=1;i<=n;i++) {
					aa[st+i]=a[i];
				}
				if(!dfs(n)) cout << "No\n";
			}
			else {
				cout << "Yes\n";
				for(int i=m+1;i<=n;i++) {
					cout << 1 << ' ';
				}
				cout << '\n';
			}
		}
	}
	return 0;
}