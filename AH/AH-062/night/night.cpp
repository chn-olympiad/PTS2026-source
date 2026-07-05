#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,nm,a[255],b[255];
bool flag=false;
deque<int> de;
vector<int> ans;
bool dfs(int now,int pre){
	if(now==m){
		for(int i=1;i<=m;i++){
			int x=de.front();
			de.pop_front();
			if(x!=b[i]){
				de.push_front(x);
				for(int j=i-1;j>0;j--)
					de.push_front(b[j]);
				return false;
			}
		}
		flag=true;
		ans.push_back(pre);
		return true;
	}
	int a,b;
	a=de.front();
	de.pop_front();
	b=de.front();
	de.pop_front();
	de.push_back(a^b);
	if(dfs(now-1,1)){
		ans.push_back(pre);
		return true;
	}else{
		de.pop_back();
		de.push_front(b);
		de.push_front(a);
	}
	a=de.back();
	de.pop_back();
	b=de.back();
	de.pop_back();
	de.push_front(a^b);
	if(dfs(now-1,2)){
		ans.push_back(pre);
		return true;
	}else{
		de.pop_front();
		de.push_back(b);
		de.push_back(a);
	}
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	if(c>=1&&c<=2){
		while(t--){
			flag=false;
			de.clear();
			ans.clear();
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				de.push_back(a[i]);
			}
			for(int i=1;i<=m;i++)
				cin>>b[i];
			dfs(n,-1);
			if(flag){
				cout<<"Yes"<<'\n';
				for(int i=ans.size()-2;i>=0;i--)
					cout<<ans[i]<<" ";
				cout<<'\n';         
			}else{
				cout<<"No"<<'\n';
			}
		}
	}else if(c==3){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++)
				cin>>a[i];
			for(int i=1;i<=m;i++)
				cin>>b[i];
			for(int i=1;i<=n;i++)
				a[i]^=a[i-1];
			if(a[n]==b[m]){
				cout<<"Yes"<<'\n';
				for(int i=1;i<n;i++)
					cout<<"1"<<" ";
				cout<<'\n';
			}else{
				cout<<"No"<<'\n';
			}
		}
	}else if(c==4){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++)
				cin>>a[i];
			for(int i=1;i<=m;i++)
				cin>>b[i];
			for(int i=1;i<=n;i++)
				a[i]^=a[i-1];
			if(m==1){
				if(a[n]==b[m]){
					cout<<"Yes"<<'\n';
					for(int i=1;i<n;i++)
						cout<<"1"<<" ";
					cout<<'\n';
				}else{
					cout<<"No"<<'\n';
				}
			}
			else{
				if(b[1]^b[m]==a[n]){
					cout<<"Yes"<<'\n';
					for(int i=1;i<n-1;i++)
						cout<<"1"<<" ";
					cout<<'\n';
				}else{
					cout<<"No"<<'\n';
				}
			}
		}
	}else{
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++)
				cin>>a[i];
			for(int i=1;i<=m;i++)
				cin>>b[i];
			if(n==m)
				cout<<"Yes"<<'\n'<<'\n';
			else
				cout<<"No"<<'\n';
		}
	}
	return 0;
}
