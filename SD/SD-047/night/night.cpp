#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,m;
int a[255],b[255];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(n==m){
			int fl=1;
			for(int i=1;i<=n;i++)fl&=(a[i]==b[i]);
			if(fl)cout<<"Yes\n";
			else cout<<"No\n";
			continue;
		}
		if(m==1){
			int ans=0;
			for(int i=1;i<=n;i++)ans^=a[i];
			if(ans==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		else{
			int fl=0;
			for(int i=0;i<(1<<(n-m));i++){
				deque<int> v;
				for(int j=1;j<=n;j++)v.push_back(a[j]);
				for(int j=1;j<=n-m;j++){
					if(i&(1<<(j-1))){
						int tp=v[0]^v[1];
						v.pop_front();v.pop_front();
						v.push_back(tp);
					}
					else{
						int tp=v[v.size()-1]^v[v.size()-2];
						v.pop_back(),v.pop_back();
						v.push_front(tp);
					}
				}
				int fla=1;
				for(int j=0;j<v.size();j++){
					if(v[j]!=b[j+1]){
						fla=0;
						break;
					}
				}
				if(fla){
					fl=1;
					cout<<"Yes\n";
					for(int j=1;j<=n-m;j++){
						if(i&(1<<(j-1)))cout<<"1 ";
						else cout<<"2 ";
					}
					cout<<"\n";
					break;
				}
			}
			if(!fl)cout<<"No\n";
		}
	}
	return 0;
}
