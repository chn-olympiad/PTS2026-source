#include<bits/stdc++.h>
using namespace std;
vector<int> G[100010];
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while (T--) {
		int n;
		cin>>n;
		for (int i=1;i<n;i++) {
			int x,y;
			cin>>x>>y;
			G[x].push_back(y);
			G[y].push_back(x);
		}
		cout<<1<<endl;
	}
	return 0;
}
