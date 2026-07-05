#include <bits/stdc++.h>
using namespace std;
int s,t,ox,oy,r;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;
	cin >> c;
	cin >> n;
	for (int i=1;i<=n-1;i++){
		int u,v;
		cin >> u >> v;
	}
	int m;
	cin >> m;
	for (int i=1;i<=m;i++){
		cin >> s >> t >> ox >> oy >> r;
		if (((s+t)%2)==0){
			cout << 0 << endl;
		}else{
			cout << 1 << endl;
		}
	}
	return 0;
}
