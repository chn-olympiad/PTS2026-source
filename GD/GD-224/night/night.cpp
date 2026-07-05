#include<bits/stdc++.h>
#include<cstdio>
using namespace std;
const int N=260;
int n,m,a[N],b[N];
deque<int> aq;
vector<int> vans;
bool fr;

void dfs(){
	if((int)vans.size()==n-m){
		aq.clear();
		for(int i=1;i<=n;i++) aq.push_back(a[i]);
		for(int i=0;i<(int)vans.size();i++){
			if(vans[i]==1){
				int x=aq.front();
				aq.pop_front();
				int y=aq.front();
				aq.pop_front();
				aq.push_back(x^y);
			}else{
				int x=aq.back();
				aq.pop_back();
				int y=aq.back();
				aq.pop_back();
				aq.push_front(x^y);
			}
		}
		for(int i=1;i<=m;i++)
			if(aq[i]!=b[i]) return;
		fr=true;
		cout<<"Yes\n";
		for(int i=0;i<(int)vans.size();i++) cout<<vans[i]<<" ";
		cout<<"\n";
		return;
	}
	vans.push_back(1);
	dfs();
	vans.pop_back();
	if(fr) return;
	vans.push_back(2);
	dfs();
	vans.pop_back();
}
void Solve12()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n==1){
		if(a[1]==b[1]) cout<<"Yes\n\n";
		else cout<<"No\n";
		return;
	}
	vans.clear();
	fr=false;
	dfs();
	if(!fr) cout<<"No\n";
	return;
}
void Solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n==1){
		if(a[1]==b[1]) cout<<"Yes\n\n";
		else cout<<"No\n";
		return;
	}
	
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int C,T=1;
	cin>>C>>T;
	while(T--){
		if(1<=C&&C<=2) Solve12();
		else Solve();
	}
	return 0;
}
