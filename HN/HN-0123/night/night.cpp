#include<bits/stdc++.h>
using namespace std;
const int Times=5e4;
mt19937 rd(chrono::steady_clock::now().time_since_epoch().count());
int c,t,n,m,a[255],b[255];
bool check(){
	int A=0,B=0;
	for(int i=1;i<=n;i++)A^=a[i];
	for(int i=1;i<=m;i++)B^=b[i];
	return A==B;
}
namespace Sub1{
	deque<int>d;
	bool fl;
	int c[255];
	void dfs(int x){
		if(fl)return;
		if(x>n-m){
			d.clear();
			for(int i=1;i<=n;i++)d.push_back(a[i]);
			for(int i=1;i<=n-m;i++){
				if(c[i]==1){
					int x=d.front();d.pop_front();
					x^=d.front();d.pop_front();
					d.push_back(x);
				}
				else{
					int x=d.back();d.pop_back();
					x^=d.back();d.pop_back();
					d.push_front(x);
				}
			}
			bool f=1;
			for(int i=1;i<=m;i++)f&=(b[i]==d.front()),d.pop_front();
			if(f){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<c[i]<<' ';
				cout<<'\n';
				fl=1;
			}
			return;
		}
		c[x]=1;dfs(x+1);
		c[x]=2;dfs(x+1);
	}
	void work(){
		d.clear();fl=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(!check()){
			cout<<"No\n";
			return;
		}
		dfs(1);
		if(!fl)cout<<"No\n";
	}
}
namespace Sub2{
	void work(){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(!check()){
			cout<<"No\n";
			return;
		}
		cout<<"Yes\n";
		for(int i=1;i<n;i++)cout<<"1 ";
		cout<<'\n';
	}
}
namespace Sub3{
	deque<int>d;
	int c[255];
	void work(){
		d.clear();
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(!check()){
			cout<<"No\n";
			return;
		}
		for(int _=1;_<=Times;_++){
			for(int i=1;i<=n-m;i++)c[i]=(rd()&1)+1;
			for(int i=1;i<=n;i++)d.push_back(a[i]);
			for(int i=1;i<=n-m;i++){
				if(c[i]==1){
					int x=d.front();d.pop_front();
					x^=d.front();d.pop_front();
					d.push_back(x);
				}
				else{
					int x=d.back();d.pop_back();
					x^=d.back();d.pop_back();
					d.push_front(x);
				}
			}
			bool f=1;
			for(int i=1;i<=m;i++)f&=(b[i]==d.front()),d.pop_front();
			if(f){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<c[i]<<' ';
				cout<<'\n';
				return;
			}
		}
		cout<<"No\n";
	}
}
void work(){
	if(c<=2)return Sub1::work();
	if(c<=3)return Sub2::work();
	return Sub3::work();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)work();
	return 0;
}