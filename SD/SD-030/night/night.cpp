#include<iostream>
#include<unordered_map>
using namespace std;
const int N=255;
int C,T,n,m;
int a[N],b[N],c[N];
unordered_map<int,int>t;
bool fl=0;
bool check(){
	int l=1,r=n;
	for(int i=1;i<=n;i++) t[i]=a[i];
	for(int i=1;i<=n-m;i++){
		if(c[i]==1){
			t[r+1]=(t[l]^t[l+1]);
			r++;
			l+=2;
		}
		else{
			t[l-1]=(t[r]^t[r-1]);
			l--;
			r-=2;
		}
	}
	for(int i=1;i<=m;i++)
		if(b[i]!=t[l+i-1]) return 0;
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++) cout<<c[i]<<" ";
	cout<<'\n';
	return 1;
}
void fd(int cnt){
	if(fl==1) return;
	if(cnt==n-m){
		if(check()) fl=1;
		return;
	}
	c[cnt+1]=1;
	fd(cnt+1);
	c[cnt+1]=2;
	fd(cnt+1);
} 
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	fl=0;
	if(n==m){
		for(int i=1;i<=n;i++){
			if(a[i]!=b[i]) cout<<"No\n";
		}
		cout<<"Yes\n\n";
		return;
	}
	fd(0);
	if(fl==0) cout<<"No\n";
}
void solve2(){
	int res=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	for(int i=1;i<=n;i++) res^=a[i];
	if(res==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<'\n';
	} 
	else cout<<"No\n";
}
void solve3(){
	int res1=0;
	int res2=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	for(int i=1;i<=n;i++) res1^=a[i];
	for(int i=1;i<=m;i++) res2^=b[i];
	if(res1==res2) cout<<"Yes\n\n";
	else cout<<"No\n";
} 
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>C>>T;
	if(C==3){
		while(T--) solve2();
		return 0;
	}
	if(C>3){
		while(T--) solve3();
		return 0;
	}
	while(T--) solve(); 
	return 0;
}
