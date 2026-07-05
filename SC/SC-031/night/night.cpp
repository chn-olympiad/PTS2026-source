#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

const int N=300;

int kkk,T,n,m,a[N],b[N];

deque<int> q;

int main(){
	#ifndef Klein
		freopen("night.in","r",stdin);
		freopen("night.out","w",stdout);
	#endif
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>kkk>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n-m<=26){
			if(n==m){
				bool flag=true;
				for(int i=1;i<=n;i++)
					if(a[i]!=b[i]) flag=false;
				if(flag) cout<<"Yes\n\n";
				else cout<<"No\n";
				continue;
			}
			bool flag=false; int ans=0;
			for(int i=0;i<(1<<(n-m));i++){
				q.clear();
				for(int j=1;j<=n;j++) q.push_back(a[j]);
				for(int j=0;j<n-m;j++){
					if((i>>j)&1){
						int num=q.back(); q.pop_back();
						num^=q.back(); q.pop_back();
						q.push_front(num);
					}
					else{
						int num=q.front(); q.pop_front();
						num^=q.front(); q.pop_front();
						q.push_back(num);
					}
				}
				bool fl=true;
				for(int j=1;j<=m;j++){
					if(q.front()!=b[j]){
						fl=false;
						break;
					}
					q.pop_front();
				}
				if(fl){
					flag=true,ans=i;
					break;
				}
			}
			if(flag){
				cout<<"Yes\n";
				for(int j=0;j<n-m;j++) cout<<((ans>>j)&1)+1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		else if(m==1){
			int num=0;
			for(int i=1;i<=n;i++) num^=a[i];
			if(num==b[1]){
				cout<<"Yes\n";
				for(int j=0;j<n-m;j++) cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		} 
		else cout<<"No\n";
	}
	return 0; 
}
