#include <bits/stdc++.h>
#define FAST ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
using namespace std;
/*
by qqqaaazzz
*/
int C,T;
int n,m;
int a[500010],b[500010];
bool win = 0;
int op[500010];

void dfs(int l,int r){
	if(r-l+1==m){
//		for (int i=l;i<=r;i++) cout << a[i] << " ";
//		cout << "\n";
//		return;
		for (int i=l;i<=r;i++) if(a[i]!=b[i-l+1+20]) return;
		cout << "Yes\n";
		for (int i=1;i<=n-m;i++) cout << op[i] << " ";
		cout << "\n";
		win = 1;
		return;
	}
	op[n-(r-l+1)+1] = 1;
	int A = a[l],B = a[l+1];
	a[r+1] = (A^B);
	dfs(l+2,r+1);
	a[l] = A,a[l+1] = B;
	if(win) return;
	
	op[n-(r-l+1)+1] = 2;
	A = a[r],B = a[r-1];
	a[l-1] = (A^B);
	dfs(l-1,r-2);
	a[r] = A,a[r-1] = B;
	return;
}

void solve(){
	if(C<=2){
		cin >> n >> m;
		for (int i=1;i<=n;i++) cin >> a[i+20];
		for (int i=1;i<=m;i++) cin >> b[i+20];
		win = 0;
		dfs(1+20,n+20);
		if(!win) cout << "No\n";
	}
	else if(C==3){
		cin >> n >> m;
		int res = 0;
		for (int i=1;i<=n;i++) cin >> a[i],res ^= a[i];
		for (int i=1;i<=m;i++) cin >> b[i];
		
		if(res!=b[1]) cout << "No\n";
		else{
			cout << "Yes\n";
			for (int i=1;i<=n-m;i++) cout << 1 << " ";
			cout << "\n";
		}
	}
	else{
		
	}
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> C >> T;
	while(T--) solve();
	return 0;
}

