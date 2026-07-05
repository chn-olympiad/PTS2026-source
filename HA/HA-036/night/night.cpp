#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
const int N=5e3+10;
int n,m,a[N],b[N],p[N];
int l,r;
map<int,int> now;
bool dfs(int x){
	if(x==n-m+1){
		now.clear();
		for(int i=1;i<=n;i++) now[i]=a[i];
		l=1,r=n;
		for(int i=1;i<=n-m;i++){
			if(p[i]==1){
				now[++r]=(now[l]^now[l+1]);
				now[l]=now[l+1]=0,l+=2;
			}
			else{
				now[--l]=(now[r]^now[r-1]);
				now[r]=now[r-1]=0,r-=2;
			}
		}
		for(int i=1;i<=m;i++)
			if(now[i+l-1]!=b[i])
				return 0;
		return 1;
	}
	p[x]=1;
	if(dfs(x+1)) return 1;
	p[x]=2;
	if(dfs(x+1)) return 1;
	return 0;
}
void solve(int c){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(1<=c&&c<=2){
		if(dfs(1)){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<p[i]<<" ";
			cout<<endl;
		}
		else cout<<"No"<<endl;
		return;
	}
	if(c==3){
		int res=0;
		for(int i=1;i<=n;i++) res=res^a[i];
		if(res==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-1;i++) cout<<"1 ";
			cout<<endl;
		}
		else cout<<"No"<<endl;
		return;
	}
	cout<<"No"<<endl;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--) solve(c);
	return 0;
}
