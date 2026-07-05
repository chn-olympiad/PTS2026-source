#include<bits/stdc++.h>//Çó 12 pts 
using namespace std;
int c,t,n,m,a[255],b[255],p[255],fl;
deque<int>q;
void dfs(int x,int y){
	if(x==y+1){
		while(!q.empty())q.pop_back();
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		for(int i=1;i<=y;i++){
			if(p[i]==1){
				int a1=q.front();
				q.pop_front();
				int a2=q.front();
				q.pop_front();
				q.push_back(a1^a2);
			}else {
				int a1=q.back();
				q.pop_back();
				int a2=q.back();
				q.pop_back();
				q.push_front(a1^a2);
			}
		}
		for(int i=1;i<=m;i++){
			if(b[i]==q.front())q.pop_front();
			else return ;
		}
		fl=1;
		return ;
	}
	p[x]=1;
	dfs(x+1,y);
	if(fl)return ;
	p[x]=2;
	dfs(x+1,y);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		fl=0;
		cin>>n>>m;
		int te=0;
		for(int i=1;i<=n;i++)cin>>a[i],te^=a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(c==3){
			if(te==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++)cout<<"1 ";
				cout<<"\n";
			}else cout<<"No\n";
		}if(c==1||c==2){
			dfs(1,n-m);
			if(!fl){
				cout<<"No\n";
				continue;
			}
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<p[i]<<" ";
			cout<<"\n";
		}
	}
	return 0;
}
/*
1 5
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

