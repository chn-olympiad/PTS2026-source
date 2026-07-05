//居然有 checker，gxyz 你看看人家 
//12pts，这分攥在手上就是踏实 
#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace kong{bool st;}
namespace zhu{
int Rhowsen,T,n,m,a[333],b[333];
deque<int> q;
void caseNle16(){
	int F=0;
	for(int S=0;S<(1<<(n-m));S++){
		q.clear();
		for(int i=1;i<=n;i++){
			q.push_back(a[i]);
		}
		for(int i=1;i<=n-m;i++){
			if((S>>(i-1))&1){
				int x=q.back();
				q.pop_back();
				int y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
			else{
				int x=q.front();
				q.pop_front();
				int y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}
		}
		int fl=1;
		for(int i=1;i<=m;i++){
			if(b[i]!=q.front()){
				fl=0;
				break;
			}
			q.pop_front();
		}
		if(fl){
			F=1;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				if((S>>(i-1))&1) cout<<2<<" ";
				else             cout<<1<<" ";
			}
			cout<<'\n';
			break;
		}
	}
	if(!F){
		cout<<"No\n";
	}
} 
void caseMle1(){
	int sum=0;
	for(int i=1;i<=n;i++) sum^=a[i];
	if(sum==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<"\n";
	}
	else{
		cout<<"No\n";
	}
} 
string main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>Rhowsen>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n<=16){
			caseNle16();
		}
		if(m==1){
			caseMle1();
		}
	}
	return "老年选手大战 3 题场";
}
}
namespace kong{bool ed;double MB(){return (&st-&ed)/1048576.0;}}
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(0);
	cerr<<zhu::main()<<'\n'<<kong::MB();
	return 0;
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
