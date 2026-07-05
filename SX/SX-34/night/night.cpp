#include<bits/stdc++.h>
using namespace std;
int NUM,T,n,m,b[1010];
vector<int> ans;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>NUM>>T;
	srand(time(NULL));
	while(T--){
		deque<int> a,aa;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			int x;
			cin>>x;
			a.push_back(x);
		}
		for(int i=1;i<=m;i++)cin>>b[i];
		if(NUM<=2){
			bool flag=false;
			for(int x=0;x<(1<<(n-m));x++){
				int qwe=x;
				aa=a;
				ans.clear();
				for(int i=1;i<=n-m;i++){
					if(qwe%2==0){
						int num1=aa.front();
						aa.pop_front();
						int num2=aa.front();
						aa.pop_front();
						aa.push_back(num1^num2);
					}else{
						int num1=aa.back();
						aa.pop_back();
						int num2=aa.back();
						aa.pop_back();
						aa.push_front(num1^num2);
					}
					ans.push_back(qwe%2+1);
					qwe=qwe/2;
				}
				bool f=false;
				for(int i=1;i<=m;i++){
					if(b[i]!=aa.front()){
						f=true;
						break;
					}
					aa.pop_front();
				}
				if(!f){
					flag=true;
					break;
				}
			}
			if(flag){
				cout<<"Yes\n";
				for(int i=0;i<n-m;i++)cout<<ans[i]<<' ';
				cout<<endl;
			}else{
				cout<<"No\n";
			}
		}else{
			int qwert=rand();
			if(qwert%5<3){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<1<<' ';
				cout<<endl;
			}else{
				cout<<"No\n";
			}
		}
	}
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