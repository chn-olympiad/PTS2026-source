#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,a[505],b[505],m,op[505],ans[505],fl;
deque<int> qa,qb;
int ck(deque<int> x,deque<int> y){
	if (x.size()!=y.size()){
		return 0;
	}
	while (x.size()){
		if (x.front()!=y.front()){
			return 0;
		}
		x.pop_front();
		y.pop_front();
	}
	return 1;
}
void dfs(int id,deque<int> q){
	if (id>n-m || fl){
		return ;
	}
	if (ck(q,qb)){
		for (int i=1;i<=id;i++){
			ans[i]=op[i];
		}
		fl=1;
		return ;
	}
	if (id>=n-m){
		return ;
	}
	deque<int> nq=q;
//	cout<<nq.back()<<endl;
	int f1=nq.front(),f2;
	nq.pop_front();
	f2=nq.front();
	nq.pop_front();
	nq.push_back(f1^f2);
	op[id+1]=1;
//	cout<<nq.back()<<endl;
	dfs(id+1,nq);
	
	nq=q;
	f1=nq.back();
	nq.pop_back();
	f2=nq.back();
	nq.pop_back();
	nq.push_front(f1^f2);
	op[id+1]=2;
	dfs(id+1,nq);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,_;
	cin>>id>>_;
	if (id<=2){
		while (_--){
			cin>>n>>m;
			for (int i=1;i<=n;i++){
				cin>>a[i];
				qa.push_back(a[i]);
			}
			for (int i=1;i<=m;i++){
				cin>>b[i];
				qb.push_back(b[i]);
			}
			fl=0;
			dfs(0,qa);
			if (fl){
				cout<<"Yes"<<endl;
				for (int i=1;i<=n-m;i++){
					cout<<ans[i]<<" ";
				}
				cout<<endl;
			}else{
				cout<<"No"<<endl;
			}
			qa.clear();
			qb.clear();
		}
	}else{
		while (_--){
			int xa=0,xb=0;
			cin>>n>>m;
			for (int i=1;i<=n;i++){
				cin>>a[i];
				xa^=a[i];
			}
			for (int i=1;i<=m;i++){
				cin>>b[i];
				xb^=b[i];
			}
			if (xa==xb){
				cout<<"Yes"<<endl;
				for (int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<endl;
			}else{
				cout<<"No"<<endl;
			}
		}
	}
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3


*/
