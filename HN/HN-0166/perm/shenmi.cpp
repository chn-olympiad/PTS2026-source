#include <bits/stdc++.h>
using namespace std;
int a[100000];
int main() {
	freopen("perm3.in","w",stdout);
	mt19937 rd(time(0));
	int c=9,t=10;
	cout<<c<<' '<<t<<'\n';
	while(t--){
	int n=100;
	for(int i=2;i<=n;i++)a[i]=i-1;
		for(int i=2;i<=n;i++)swap(a[i],a[rd()%(n-1)+2]);
			cout<<n<<'\n';
			for(int i=1;i<=n;i++)cout<<a[i]<<' ';
				cout<<'\n';
	}
	return 0;
}