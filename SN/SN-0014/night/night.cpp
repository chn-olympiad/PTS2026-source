#include<bits/stdc++.h>
using namespace std;
int id,t,n,m,a[100005],b[100005],d[100005];
deque<int> c;
int q(){
	c.clear();
	for(int i=1;i<=n;i++){
		c.push_back(a[i]);
	}
	for(int i=1;i<=n-m;i++){
		if(d[i]==0){
			int u=c.front();
			c.pop_front();
			int v=c.front();
			c.pop_front();
			c.push_back((u^v));
		}
		else{
			int u=c.back();
			c.pop_back();
			int v=c.back();
			c.pop_back();
			c.push_front((u^v));			
		}
		d[i]++;
	}
	int tot=0;
	for(int i:c){
		tot++;
		if(i!=b[tot]){
			return 0;
		}
	}
	cout<<"Yes"<<endl;
	for(int i=1;i<=n-m;i++){
		cout<<d[i]<<" ";
	}
	cout<<endl;
	return 1;
}
void q1(){
	for(int i=0;i<(1<<(n-m));i++){
		for(int j=0;j<(n-m);j++){
			d[j+1]=(((i>>j)&1));
		}
		if(q()==1){
			return;
		}
	}
	cout<<"No"<<endl;	
}
void sol(){
	cin>>n>>m;
	int o=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		o^=a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(n<=16){
		q1();
		return;
	}
	if(m==1){
		if(o==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-1;i++){
				cout<<"2"<<" ";
			}
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
		return;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>id>>t;
	for(int i=1;i<=t;i++){
		sol();
	}
}
