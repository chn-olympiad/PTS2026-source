#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=1e5+5;
int n,m,o;
int a[MAXN],b[MAXN];
int q[MAXN],l,r;
bool ok;
vector<int> vec,ans;
void dfs(int x){
	if(ok){
		return ;
	}
	if(x==n-m+1){
		for(int i=l;i<=r;i++){
			if(q[i]!=b[i-l+1]){
				return ;
			}
		}
		ok=1;
		ans=vec;
		return ;
	}
	int xx=q[l],y=q[l+1];
	q[++r]=(xx^y);
	l+=2;
	vec.push_back(1);
	dfs(x+1);
	r--;
	q[--l]=y;
	q[--l]=xx;
	vec.pop_back();
	xx=q[r],y=q[r-1];
	q[--l]=(xx^y);
	r-=2;
	vec.push_back(2);
	dfs(x+1);
	l++;
	q[++r]=y;
	q[++r]=xx;
	vec.pop_back();
}
void solve(){
	cin>>n>>m;
	int cur=0;
	l=50000,r=49999;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		cur^=a[i];
		q[++r]=a[i];
	}
	int sum=0;
	for(int i=1;i<=m;i++){
		cin>>b[i];
		sum^=b[i];
	}
	if(o<=2){
		vec.clear();
		ans.clear();
		ok=0;
		dfs(1);
		if(ok){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<ans[i-1]<<" ";
			}
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
	}else{
		if(cur==sum){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<1<<" ";
			}
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t;
	cin>>o>>t;
	while(t--){
		solve();
	}
	return 0;
}