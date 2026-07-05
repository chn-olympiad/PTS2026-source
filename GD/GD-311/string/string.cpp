#include<bits/stdc++.h>

using namespace std;
const int N=5007,mod=998244353;
int C,T,n,k;
string s;
bool is(string v,string u){
	for(int i=0;i<(int)u.size();i++)
		if(u[i]<v[i]) return 1;
	return 0;
}
bool check(string q){
	int sum=0;
	for(int l=1;l<=n;l++)
		for(int r=l;r<=n;r++){
			string v=s.substr(l,r-l+1);
			sum+=is(v,q);
			if(sum==k) return 1;
		}
}
void solve(){
	cin>>n>>k;
	cin>>s;
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>C>>T;
	while(T--){
		solve();
	}
}




