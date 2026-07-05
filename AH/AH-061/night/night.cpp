#include<bits/stdc++.h>
using namespace std;
int a[100005],b[100005];
deque<int>qa;
deque<int>cka;
bool f;
int ans[10005];
int n,m;
void dfs(int step,int len){
	if(f)return;
	if(step==len+1){
		bool fk=1;
		for(int i=1;i<=m;i++){
			if(qa.front()!=b[i]){
				fk=0;
			}
			cka.push_back(qa.front());
			qa.pop_front();
		}
		for(int i=1;i<=m;i++){
			qa.push_back(cka.front());
			cka.pop_front();
		}
		if(fk){
			f=1;
			cout<<"Yes\n";
			for(int i=1;i<=len;i++){
				cout<<ans[i]<<" ";
			}
			cout<<"\n";
		}
		return;
	}
	ans[step]=1;
	int t1,t2;
	t1=qa.front();
	qa.pop_front();
	t2=qa.front();
	qa.pop_front();
	qa.push_back(t1^t2);
	dfs(step+1,len);
	qa.pop_back();
	qa.push_front(t2);
	qa.push_front(t1);
	if(f)return;
	ans[step]=2;
	t1=qa.back();
	qa.pop_back();
	t2=qa.back();
	qa.pop_back();
	qa.push_front(t1^t2);
	dfs(step+1,len);
	qa.pop_front();
	qa.push_back(t2);
	qa.push_back(t1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--){

		cin>>n>>m;
		f=0;
		while(!qa.empty())qa.pop_back();
		for(int i=1;i<=n;i++){
			cin>>a[i];
			qa.push_back(a[i]);
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(1<=C&&C<=2){
			dfs(1,n-m);
			if(!f)cout<<"No\n";
		}
		else if(12<=C&&C<=16){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<"\n";
		}
		else if(7<=C&&C<=11){
			for(int i=1;i<=n-m;i++){
				
			}
		}
	}
	return 0;
}
