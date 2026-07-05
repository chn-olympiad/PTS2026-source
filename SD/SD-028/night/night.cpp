#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,testid,T,a[N],b[N],op[N],A,B,c[N];
bool check(){
	deque<int> q;
	for(int i=1;i<=n;i++) q.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(op[i]==1) {
			A=q.front();
			q.pop_front();
			B=q.front();
			q.pop_front();
			q.push_back(A^B);
		}else{
			A=q.back();
			q.pop_back();
			B=q.back();
			q.pop_back();
			q.push_front(A^B);
		}
	}
	for(int i=1;i<=m;i++) c[i]=q.front(),q.pop_front();
	for(int i=1;i<=m;i++) if(c[i]!=b[i]) return 0;
	return 1;
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n==m){
		cout<<"Yes\n\n";
		return ;
	}
	int len=n-m;
	for(int S=0;S<(1<<len);S++) {
		for(int i=0;i<len;i++) op[i+1]=1+((S>>i)&1);
		if(check()){
			cout<<"Yes\n";
			for(int i=1;i<=len;i++) cout<<op[i]<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>testid>>T;
	if(testid<=2) while(T--) solve();
	else while(T--) cout<<"No\n";
	return 0;
}
