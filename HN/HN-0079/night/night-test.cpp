#include<bits/stdc++.h>
#define eps 1e-7
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
typedef long double LD;
typedef long long LL;
typedef unsigned long long ULL;
typedef pair<int,int> pii;
#define fi first
#define se second
#define MOD 998244353
#define MAXN 255
int C,n,m,a[305],b[305];
vector<int>ans;
typedef pair<int,vector<int> > piv;
bool dfs(int dep,deque<piv>&Q){
	if(dep==n-m+1){
		auto t=Q;
		for(int i=1;i<=m;i++){
			if(b[i]!=Q.front().fi)return 0;
			Q.pop_front();
		}
		for(int i=1;i<=m;i++){
			auto[x,v]=t.front();
			t.pop_front();
			sort(v.begin(),v.end());
			cout<<i<<": ";
			for(int x:v)cout<<x<<' ';
			cout<<'\n';
		}
		puts("Yes");
		return 1;
	}
	{
	deque<piv>q=Q;
	auto[x,v1]=q.front();q.pop_front();
	auto[y,v2]=q.front();q.pop_front();
	for(int x:v2)v1.push_back(x);
	q.push_back({x^y,v1});
	if(dfs(dep+1,q))return ans.push_back(1),1;
	}
	{
	deque<piv>q=Q;
	auto[x,v1]=q.back();q.pop_back();
	auto[y,v2]=q.back();q.pop_back();
	for(int x:v2)v1.push_back(x);
	q.push_front({x^y,v1});
	if(dfs(dep+1,q))return ans.push_back(2),1;
	}
	return 0;
}
void work1(){
	deque<piv>Q;
	for(int i=1;i<=n;i++)Q.push_back({a[i],{i}});
	ans.clear();
	if(!dfs(1,Q))return puts("No"),void();
	reverse(ans.begin(),ans.end());
	for(int x:ans)cout<<x<<' ';
	puts("");
}
void solve(){
	cin>>n>>m;
	int S1=0,S2=0;
	for(int i=1;i<=n;i++)cin>>a[i],S1^=a[i];
	for(int i=1;i<=m;i++)cin>>b[i],S2^=b[i];
	if(S1!=S2)return puts("No"),void();
	if(C<=2)return work1();
	if(m==1||n==m){
		puts("Yes");
		for(int i=1;i<=n-m;i++)cout<<"1 ";
		cout<<'\n';
		return;
	}
}
signed main(){
	freopen("night2.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;
	cin>>C>>T;
	while(T--)solve();

	return 0;
}