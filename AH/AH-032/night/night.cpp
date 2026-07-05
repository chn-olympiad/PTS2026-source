#include<bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define ALL(x) x.begin(),x.end()
#define debug(x) cerr<<"["<<#x<<"]: "<<x<<"\n";
using namespace std;
const int INF=1e18;
const int MOD1=1e9+7,MOD2=998244353;
const int MOD=MOD1;
const int N=100005;
int n,m,a[N],b[N];
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(m==1){
		int s=0;
		for(int i=1;i<=n;i++){
			s^=a[i];
		}
		if(s==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
		return;
	}
	if(n==m){
		for(int i=1;i<=n;i++){
			if(a[i]!=b[i]){
				cout<<"No\n";
				return;
			}
		}
		cout<<"Yes\n\n";
		return;
	}
	int ans=-1;
	for(int i=0;i<(1<<(n-m));i++){
		deque<int> vec;
		for(int j=1;j<=n;j++){
			vec.push_back(a[j]);
		}
		for(int j=0;j<n-m;j++){
			if((i>>j)&1){
				int x=vec.back();vec.pop_back();
				int y=vec.back();vec.pop_back();
				vec.push_front(x^y);
			}else{
				int x=vec.front();vec.pop_front();
				int y=vec.front();vec.pop_front();
				vec.push_back(x^y);
			}
		}
		bool flg=1;
		for(int j=0;j<m;j++){
			if(vec[j]!=b[j+1]){
				flg=0;
				break;
			}
		}
		if(flg){
			ans=i;
			break;
		}
	}
	if(ans!=-1){
		cout<<"Yes\n";
		for(int i=0;i<n-m;i++){
			cout<<(((ans>>i)&1)?"2 ":"1 ");
		}
		cout<<"\n";
	}else{
		cout<<"No\n";
	}
}
void solve2(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	int s=0;
	for(int i=1;i<=n;i++){
		s^=a[i];
	}
	for(int i=1;i<=n;i++){
		if(b[1]==a[i]&&b[2]==(s^a[i])){
			cout<<"Yes\n\n";
			return;
		}
	}
	for(int i=1;i<=n;i++){
		if(b[2]==a[i]&&b[1]==(s^a[i])){
			cout<<"Yes\n\n";
			return;
		}
	}
	cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int testcase=1,cid=0,multitest=1;
	if(multitest)cin>>cid>>testcase;
	while(testcase--){
		if(cid==4||cid==5||cid==6){
			solve2();
		}else{
			solve();
		}
	}
	return 0;
}
