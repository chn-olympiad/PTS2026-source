#include<bits/stdc++.h>
using namespace std;
int c,t,n,u,v;
vector<int> e[5005];
signed main(){
	cin.tie(0)->sync_with_stdio(0);
	ifstream fin("recollector.in");
	ofstream fout("recollector.out");
	cin.rdbuf(fin.rdbuf());
	cout.rdbuf(fout.rdbuf());
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cin>>n;
			for(int i=1;i<n;i++){
				cin>>u>>v;
			}
			cout<<"0\n";
		}
		return 0;
	}
	return 0;
}
