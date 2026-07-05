#include<bits/stdc++.h>
using namespace std;
int a[260],b[260];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int _,t;
	cin>>_>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		int k=n-m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			int s=0;
			for(int i=1;i<=n;i++)s^=a[i];
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}else cout<<"No\n";
			continue;
		}
		if(n==m){
			bool fl=0;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i])fl=1;
			}
			if(fl)cout<<"No\n";
			else cout<<"Yes\n\n";
			continue;
		}
		if(k>16){
			int s=0,ss=0;
			for(int i=1;i<=n;i++)s^=a[i];
			for(int i=1;i<=m;i++)ss^=b[i];
			if(s==ss){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}else cout<<"No\n";
			continue;
		}
		bool fg=0;
		for(int s=0;s<(1<<k);s++){
			deque<int>q;
			for(int i=1;i<=n;i++)q.push_back(a[i]);
			string o="";
			for(int i=0;i<k;i++){
				if(s&(1<<i)){
					o+="1 ";
					int x=q.front();
					q.pop_front();
					int y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}else{
					o+="2 ";
					int x=q.back();
					q.pop_back();
					int y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
			}
			bool fl=1;
			for(int i=1;i<=m;i++){
				int x=q.front();
				q.pop_front();
				if(x!=b[i])fl=0;
			}
			if(fl){
				fg=1;
				cout<<"Yes\n"<<o<<"\n";
				break;
			}
		}
		if(!fg){
			cout<<"No\n";
			continue;
		}
	}
	return 0;
} 
