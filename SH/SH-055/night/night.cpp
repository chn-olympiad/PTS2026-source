#include<bits/stdc++.h>
using namespace std;
int a[305];
int b[305];
deque<int> q;
void solve(int c){
	int n,m;
	cin>>n>>m;
	int aa=0,bb=0;
	for(int i=1;i<=n;i++)cin>>a[i],aa^=a[i];
	for(int i=1;i<=m;i++)cin>>b[i],bb^=b[i];
	//cout<<"_________!!!!!!________"<<endl;
	if(aa!=bb){
		cout<<"No\n";
		return;
	}
	if(n-m<=16){
		int opt=-1;
		for(int i=0;i<(1<<(n-m));i++){
			//cout<<i<<endl;
			q.clear();
			for(int j=1;j<=n;j++)q.push_back(a[j]);
			for(int j=0;j<(n-m);j++){
				if(i&(1<<j)){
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
				//if(q.size()<m)cout<<q.size()<<"????????????"<<endl;
			}
			bool flag=1;
			for(int i=1;i<=m;i++){
				if(q.front()!=b[i])flag=0;
				q.pop_front();
			}
			if(flag){
				opt=i;
				break;
			}
		}
		//cout<<opt<<endl;
		if(opt==-1)cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int j=0;j<(n-m);j++)cout<<2-bool(opt&(1<<j))<<' ';
			cout<<'\n';
		}
	}
	else{
		cout<<"Yes\n";
		for(int j=0;j<(n-m);j++)cout<<2<<' ';
		cout<<'\n';
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		solve(c);
	}
}
