#include<bits/stdc++.h>
using namespace std;
int n,m,c,t,a[300],b[300],yh[300],lin[60],yhb;
int check(){
	deque<int> cop;
	for(int i=1;i<=n;i++)cop.push_back(a[i]);
	for(int i=1;i<=n-m;i++){
		if(lin[i]==1){
			int x=cop.front();cop.pop_front();
			int y=cop.front();cop.pop_front();
			cop.push_back(x^y);
		}
		if(lin[i]==2){
			int x=cop.back();cop.pop_back();
			int y=cop.back();cop.pop_back();
			cop.push_front(x^y);
		}
	}
	for(int i=1;i<=m;i++){
		int x=cop.front();cop.pop_front();
		if(b[i]!=x)return 0;
	}
	return 1;
}
int dfs(int u){
	if(u==n-m+1)return check();
	lin[u]=1;
	if(dfs(u+1))return 1;
	lin[u]=2;
	if(dfs(u+1))return 1;
	return 0;
}
int check2(){
	stack<int> l,r;
	for(int i=4;i<=n;i++)r.push(a[i]);
	for(int i=1;i<=n-m;i++){
		if(lin[i]==1){
			int x=l.top();l.pop();
			int y=l.top();l.pop();
			r.push(x^y);
		}
		if(lin[i]==2){
			int x=r.top();r.pop();
			int y=r.top();r.pop();
			l.push(x^y);
		}
	}
	for(int i=m;i>=4;i++){
		int x=r.top();r.pop();
		if(b[i]!=x)return 0;
	}
	return 1;
}
int dfs2(int u,int x1,int x2,int ls,int rs){
	if(u==n-m+1)return check2();
	if(x1>=0&&ls>=2){
		lin[u]=1;
		if(dfs2(u+1,x1-1,x2,ls-2,rs+1))return 1;
	}
	if(x2>=0&&rs>=2){
		lin[u]=2;
		if(dfs2(u+1,x1,x2-1,ls+1,rs-2))return 1;
	}
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	if(c==3){
		while(t--){
			cin>>n>>m;
			int ans=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				ans=ans^a[i];
			}
			cin>>b[1];
			if(ans==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++)cout<<"1 ";
				cout<<endl;
			}
			else cout<<"No\n";
		}
	}
	else if(c>=1&&c<=2){
		while(t--){
			cin>>n>>m;
			memset(lin,0,sizeof(lin));
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=1;i<=m;i++)cin>>b[i];
			if(dfs(1)){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<lin[i]<<" ";
				cout<<endl;
			}
			else cout<<"No\n";
		}
	}
	/*else if(c>=4&&c<=6){
		while(t--){
			cin>>n>>m;
			memset(yh,0,sizeof(yh));
			for(int i=1;i<=n;i++){
				cin>>a[i];
				yh[i]=yh[i-1]^a[i];
			}
			for(int i=1;i<=m;i++)cin>>b[i];
			int c=b[1]^b[2];
			if(c!=yh[n])cout<<"No\n";
			else{
				for(int i=1;i<n;i++){
					int d=a[]
				}
			}
		}
	}*/
	else if(c>=7&&c<=11){
		while(t--){
			cin>>n>>m;
			memset(yh,0,sizeof(yh));
			yhb=0;
			for(int i=1;i<=n;i++){
				cin>>a[i];
				if(i>=4)yh[i]=yh[i-1]^a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
				if(i>=4)yhb=yhb^b[i];
			}
			if((n-m)%3!=0)cout<<"No\n";
			else if(yhb!=yh[n])cout<<"No\n";
			else{
					cout<<"Yes\n";
					for(int i=1;i<=n-m;i++)cout<<1<<" ";
					cout<<endl;
			}
		}
	}
	return 0;
}
