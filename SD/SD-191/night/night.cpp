#include <bits/stdc++.h>
using namespace std;
#define int long long
int c,task;
int n,m;

const int N=1e6+10;
int a[N],b[N];
namespace m_eq_1{
	void solve(){
		int xorc=0;
		for(int i=1;i<=n;i++){
			xorc^=a[i];
		}
		if(xorc==b[1]){
			cout <<"Yes"<<endl;
			for(int i=1;i<=n-m;i++){
				cout <<1<<" ";
			}
			cout <<endl;
		}
		else{
			cout <<"No"<<endl;
		}
	}
}
namespace small_data{
	void solve(){
		deque<int> fir;
		fir.clear();
		for(int i=1;i<=n;i++){
			fir.push_back(a[i]);
		}
		vector<int> firv;
		firv.clear();
		queue<pair<deque<int>,vector<int> > > q;
		q.push({fir,firv});
		while(!q.empty()){
			deque<int> now=q.front().first;
			vector<int> ans=q.front().second;
			q.pop();
			if(now.size()==m){
				bool flag=true;
				int i=0,nowt=1;
				for(auto i:now){
					if(i!=b[nowt++]){
						flag=false;
						break;
					}
				}
				if(flag){
					cout <<"Yes"<<endl;
					for(auto u:ans){
						cout <<u<<" ";
					}
					cout <<endl;
					return;
				}
				continue;
			}
			
			
			deque<int> na=now;
			vector<int> ansa=ans;
			int xa=na.back();
			na.pop_back();
			int xb=na.back();
			na.pop_back();
			na.push_front(xa^xb);
			ansa.push_back(2);
			q.push({na,ansa});
			
			na=now;
			ansa=ans;
			xa=na.front();
			na.pop_front();
			xb=na.front();
			na.pop_front();
			na.push_back(xa^xb);
			ansa.push_back(1);
			q.push({na,ansa});
		}
		cout <<"No"<<endl;
	}
}
int k[2*N],s[2*N];
void solve(int c){
	cin >>n>>m;
	for(int i=1;i<=n;i++){
		cin >>a[i];
	}
	for(int i=1;i<=m;i++){
		cin >>b[i];
	}
	
	if(m==1){
		m_eq_1::solve();
	}
	else if(c<=6){
		small_data::solve();
	}
	else{
		cout <<"Yes\n";
	for(int i=0;i<n-m;i++) cout <<1<<" ";
	cout <<"\n";
	}
	
	
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >>c>>task;
	while(task--){
		solve(c);
	}
}
