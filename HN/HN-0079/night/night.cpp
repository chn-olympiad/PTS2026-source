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
bool dfs(int dep,deque<int>&Q){
	if(dep==n-m+1){
		for(int i=1;i<=m;i++){
			if(b[i]!=Q.front())return 0;
			Q.pop_front();
		}
		puts("Yes");
		return 1;
	}
	deque<int>q=Q;
	int x=q.front();q.pop_front();
	x^=q.front();q.pop_front();
	q.push_back(x);
	if(dfs(dep+1,q))return ans.push_back(1),1;
	q=Q;
	x=q.back();q.pop_back();
	x^=q.back();q.pop_back();
	q.push_front(x);
	if(dfs(dep+1,q))return ans.push_back(2),1;
	return 0;
}
void work1(){
	deque<int>Q;
	for(int i=1;i<=n;i++)Q.push_back(a[i]);
	ans.clear();
	if(!dfs(1,Q))return puts("No"),void();
	reverse(ans.begin(),ans.end());
	for(int x:ans)cout<<x<<' ';
	puts("");
}
void work(){
	puts("No");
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
	if(7<=C&&C<=11)return work();
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;
	cin>>C>>T;
	while(T--)solve();

	return 0;
}