//GZ-038 张景奕 北京师范大学贵阳附属中学 
#include <bits/stdc++.h>

using namespace std;
int c,T,n,m;
const int N=260;
deque <int> a,b;
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--) {
		cin>>n>>m;
		int k,now=0,need=0;
		for(int i=1;i<=n;i++) {
			cin>>k;
			now^=k;
		}
		cin>>need;
		if(now!=need) {
			cout<<"No\n";
		} else {
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<'\n';
		}
	}
	return 0;
}
