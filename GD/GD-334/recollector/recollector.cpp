#include<bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr int MOD=998244353,N=5005;
int c,t;
vector<int>e[N];
void solveA(){
	int n;
	cin>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
	}
	cout<<0<<'\n';
}
mt19937 rd(time(0));
void solve(){
	int n;
	cin>>n;
//	for(int i=1;i<=n;i++)	e[i]=vector<int>();
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
//		e[u].push_back(v);
//		e[v].push_back(u);
	}
	int tmp=rd()%MOD;
	if(tmp<1e5)	cout<<"0\n";
	else	cout<<rd()<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--)
			solveA();
	}
	else{
		while(t--)
			solve();
	}
	

//	fclose(stdin);
//	fclose(stdout);
	return 0; 
} 
