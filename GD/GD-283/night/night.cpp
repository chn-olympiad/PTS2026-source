#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int MAXN=505,inf=0x3f3f3f3f,mod=998244353;
typedef long long ll;
typedef pair<int,int> pir;
int id,T,n,m,a[MAXN],b[MAXN];
deque<int> q;
string op;
bool dfs(int now){
	if(q.size()<2)
		return 0;
	if(now==n-m){
		int j=0;
		for(auto i=q.begin();i!=q.end();++i){
			++j;
			if(*i!=b[j])
				return 0;
		}
		cout<<"Yes\n";
		for(auto i:op)
			cout<<i<<" ";
		cout<<"\n";
		return 1;
	}
	int x=q.front();q.pop_front();
	int y=q.front();q.pop_front();
	q.push_back(x^y);
	op+='1';
	if(dfs(now+1))
		return 1;
	op.pop_back();
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	x=q.back();q.pop_back();
	y=q.back();q.pop_back();
	q.push_front(x^y);
	op+='2';
	if(dfs(now+1))
		return 1;
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
	op.pop_back();
	return 0;
}
void solve(){
	cin>>n>>m;
	q.clear();
	op="";
	for(int i=1;i<=n;i++){
		cin>>a[i];
		q.push_back(a[i]);
	}
	for(int i=1;i<=m;i++)
		cin>>b[i];
	if(!dfs(0))
		cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin>>id>>T;
	while(T--)
		solve();
	return 0;
}

