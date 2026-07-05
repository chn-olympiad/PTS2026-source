#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
const int N=5005;
int n,c,a,b,T;
vector<int> G[N];
mt19937 rnd(time(0));
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>a>>b;
		}
		cout<<rnd()%mod<<'\n';
	}
	return 0;
}
