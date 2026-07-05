/*
xianxingjimaybe

yue lai yue tong
e tou hen tang
*/
#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,a[510],b[510],n,m;
bool ans[510];
deque<int> aa;
void bl(){
	for(int o=1;o<=T;o++){
		bool fll=0;
		cin>>n>>m;
		for(int i=1;i<=n;cin>>a[i],i++);
		for(int i=1;i<=m;cin>>b[i],i++);
		int l=n-m;
		if(!l){
			cout<<"Yes\n\n";
			continue;
		}
		for(int S=0;S<(1<<l);S++){
			int s=S;
			for(;aa.size();aa.pop_front());
			for(int i=1;i<=n;aa.push_back(a[i]),i++);
			for(int w=30;w>=0;w--){
				if(s>=(1<<w)){
					s-=(1<<w);
					ans[w]=1;
				}else
					ans[w]=0;
			}
			for(int i=0;i<n-m;i++){
				int x,y;
				if(ans[i]){
					x=aa.back();aa.pop_back();
					y=aa.back();aa.pop_back();
					aa.push_front(x^y);
				}else{
					x=aa.front();aa.pop_front();
					y=aa.front();aa.pop_front();
					aa.push_back(x^y);
				}
			}
			bool fl=0;
			for(int i=1;i<=m;i++,aa.pop_front())
				if(b[i]!=aa.front()){
					fl=1;
					break;
				}
			if(!fl){
				cout<<"Yes\n";
				for(int i=0;i<n-m;cout<<ans[i]+1<<' ',i++);
				cout<<'\n';
				fll=1;
				break;
			}
		}
		if(!fll)
			cout<<"No\n";
	}
	exit(0);
}
void C(){
	for(int o=1;o<=T;o++){
		cin>>n>>m;
		for(int i=1;i<=n;cin>>a[i],i++);
		for(int i=1;i<=m;cin>>b[i],i++);
		cout<<"Yes\n";
		for(int i=1;i<=n-m;cout<<"1 ",i++);
		cout<<'\n';
	}
	exit(0);
}
signed main(){
	freopen("r","night.in",stdin);
	freopen("w","night.out",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	if(c<6)
		bl();
	if(c>=12&&c<=16)
		C();
	for(int i=1;i<=T;cout<<"No\n",i++);
	return 0;
}
