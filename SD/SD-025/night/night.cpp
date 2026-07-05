#include<bits/stdc++.h>
using namespace std;
const int N=260;
int C,T,n,m,a[N],b[N],flag;
vector<int>res,l;
deque<int>q;
void check(){
	int p=0;
	for(auto i:q){
		p++;
		if(i!=b[p])
			return ;
	}
	flag=1;
	res=l;
}
void dfs(){
	if(flag)
		return ;
	if((int)q.size()==m){
		check();
		return ;
	}
	int x=q.front();
	q.pop_front();
	int y=q.front();
	q.pop_front();
	q.push_back(x^y);
	l.push_back(1);
	dfs();
	q.pop_back();
	q.push_front(y);
	q.push_front(x);
	l.pop_back();
	if(flag)
		return ;
	
	x=q.back();
	q.pop_back();
	y=q.back();
	q.pop_back();
	q.push_front(x^y);
	l.push_back(2);
	dfs();
	q.pop_front();
	q.push_back(y);
	q.push_back(x);
	l.pop_back();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++)
				sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++)
					cout<<1<<" ";
				cout<<'\n';
			}
			else
				cout<<"No"<<'\n';
			continue;
		}
		else{
			flag=0;
			q.clear();
			res.clear();
			for(int i=1;i<=n;i++)
				q.push_back(a[i]);
			dfs();
			if(flag){
				cout<<"Yes"<<'\n';
				for(auto i:res)
					cout<<i<<" ";
				cout<<'\n';
			}
			else
				cout<<"No"<<'\n';
		}
	}
	return 0;
}
