#include<bits/stdc++.h>
using namespace std;
#define N 255
int c,t; 
int a[N],b[N];
int s[N];
int d[N];
int n,m;
int que(int l,int r){
	return s[r]^s[l-1];
}
bool chk(){
	int s=4;
	int i=4;
	int u=3;
	for(;a[s]==b[s]&&i<=m;s++,i++,u++);
	for(;i<=m;i++){
		for(int t=s+3;t<=n;t+=3){
			if(b[i]==que(s,t)){
				d[i]=t;
				s=t+1;
				goto nt;
			}
		}
		cout<<"No\n";
		return 0;
		nt:;
	}
	cout<<"Yes\n";
	for(int i=m;i>u;i--){
		int t=d[i]/3;
		for(;t>1;t--)cout<<"2 2 1 ";
		cout<<"2 2 ";
	}
	for(int i=m;i>u;i--)cout<<"1 ";
	cout<<'\n';
	return 1;
}
bool chk(int o){
	deque<int>q;
	for(int i=1;i<=n;i++)q.push_back(a[i]);
	for(int i=0;i<n-m;i++){
		if(((o>>i)&1)==0){
			int s,t;
			s=q.front();q.pop_front();
			t=q.front();q.pop_front();
			q.push_back(s^t);
		}else{
			int s,t;
			s=q.back();q.pop_back();
			t=q.back();q.pop_back();
			q.push_front(s^t);
		}
	}
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i])return 0;
		q.pop_front();
	}
	return 1;
}
signed main(){
//	freopen("night.in","r",stdin);
//	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	if(c<=2){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=1;i<=m;i++)cin>>b[i];
			for(int o=0;o<(1<<(n-m));o++){
				if(chk(o)){
					cout<<"Yes\n";
					for(int i=0;i<n-m;i++){
						cout<<((o>>i)&1)+1<<' '; 
					}
					cout<<'\n';
					goto nt;
				} 
			}
			cout<<"No\n";
			nt:;
		}
	}else if(c==3){
		while(t--){
			cin>>n>>m;
			int o=0;
			for(int i=1;i<=n;i++)cin>>a[1],o^=a[1];
			cin>>b[1];
			if(o==b[1]){
				cout<<"Yes\n"; 
				for(int i=1;i<=n-m;i++)cout<<1<<' ';
				cout<<'\n';
			}else cout<<"No\n";
		} 
	}else if(c<=6){
		
	}else if(c<=21){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++)cin>>a[i],s[i]=s[i-1]^a[i];
			for(int i=1;i<=m;i++)cin>>b[i];
			chk();
		}
	}
	return 0;
} 
