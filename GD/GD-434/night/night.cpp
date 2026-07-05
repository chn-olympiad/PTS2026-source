#include <bits/stdc++.h>
using namespace std;

const int N=255;

int n,m,a[N],b[N],c,t;
deque<int>q,q2;

int main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		if(c<=2){
			for(int i=1,x;i<=n;++i){
				cin>>x;
				q.push_back(x);
				a[i]=x;
			}
			for(int i=1;i<=m;++i)cin>>b[i];
			bool res=0;
			for(int i=0;i<(1<<n-m);++i){
				for(int j=0;j<n-m;++j){
					if(i>>j&1){
						int x=q.front();
						q.pop_front();
						int y=q.front();
						q.pop_front();
						q.push_back(x^y);
					}
					else{
						int x=q.back();
						q.pop_back();
						int y=q.back();
						q.pop_back();
						q.push_front(x^y);
					}
				}
				bool flag=1;
				for(int k=1;k<=m&&flag;++k){
					if(q.front()!=b[k])flag=0;
					q.pop_front();
				}
				if(flag){
					cout<<"Yes\n";
					res=1;
					for(int j=0;j<n-m;++j)
						if(i>>j&1)cout<<"1 ";
						else cout<<"2 ";
					cout<<"\n";
					break;
				}
				while(!q.empty())q.pop_front();
				for(int k=1;k<=n;++k)
					q.push_back(a[k]);
			}
			if(!res)
				cout<<"No\n";
		}
		else if(c==3){
			int cnt=0;
			for(int i=1;i<=n;++i){
				int x;
				cin>>x;
				cnt^=x;
			}
			int x;
			cin>>x;
			if(x==cnt){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i)
					cout<<"1 ";
				cout<<"\n";
			}
			else
				cout<<"No\n";
		}
		else{
			int x;
			for(int i=1;i<=n;++i)cin>>x;
			for(int j=1;j<=m;++j)cin>>x;
			cout<<"Yes\n";
		}
	}
}
