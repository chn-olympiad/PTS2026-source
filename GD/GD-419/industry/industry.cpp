#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=100005;
int c,n,uu,vv,m;
vector<int> g[N];
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c;
	cin >> n;
	for(int i=1;i<n;i++){
		cin >> uu >> vv; 
	}
	cin >> m;
	while(m--){
		int q=0;
		cin >> c >> n >> uu >> vv >>q;
		cout << (c+n+uu+vv+q)%2;
	}
}
