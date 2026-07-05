#include<bits/stdc++.h>
using namespace std;
constexpr int N=255;
deque<int>q,k;int n,m,st[N];
bool f;
inline void dfs(int step){
	if(step==n-m){if(q==k)f=true;return;}
	if(f)return;int x,y;
	x=q.front();q.pop_front();
	y=q.front();q.pop_front();
	st[step]=1,q.push_back (x^y);dfs(step+1);
	q.pop_back ();q.push_front(y);q.push_front(x);
	if(f)return;
	x=q.back ();q.pop_back ();
	y=q.back ();q.pop_back ();
	st[step]=2,q.push_front(x^y);dfs(step+1);
	q.pop_front();q.push_back (y);q.push_back(x);
}
inline void solve(){
	cin>>n>>m;
	f=false;
	int ans=0;q.clear();k.clear();
	for(int i=0,x;i<n;++i)cin>>x,q.emplace_back(x),ans^=x;
	for(int i=0,x;i<m;++i)cin>>x,k.emplace_back(x),ans^=x; 
	if(ans!=0){cout<<"No\n";return;}
	dfs(0);
	if(f){cout<<"Yes\n";for(int i=0;i<n-m;++i)cout<<st[i]<<' ';cout<<'\n';}
	else{cout<<"No\n";}
}int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;cin>>c>>T;while(T--)solve();
	return 0;
}
/*

*/
/*Win@2026SX_Day1#AK!*/
