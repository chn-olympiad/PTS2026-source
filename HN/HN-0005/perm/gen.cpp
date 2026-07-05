#include<bits/stdc++.h>
using namespace std;
int tc=0,T=10,n=500,p[30005];
mt19937 rng(random_device{}());
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout<<tc<<' '<<T<<'\n',iota(p,p+n,0);
	while(T--){
		cout<<n<<'\n',shuffle(p,p+n,rng);
		for(int i=0;i<n;i++)
			cout<<p[i]<<' ';
		cout<<'\n';
	}
	return 0;
}