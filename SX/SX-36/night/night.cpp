#include<bits/stdc++.h>
using namespace std;
bool you=false;
int a[255],b[255],n,m;
deque<int> c;
void bi(int h){
	if(h>n-m){
	stack<int> ls;
	for(int i=1;i<=m;i++){
		if(c.front()!=a[i])
		{
			while(!ls.empty()){
			c.push_front(ls.top());
			ls.pop();
			}
			return;
		}
		ls.push(c.front());
		c.pop_front();
	}
	you=true;
	return;
	}
	b[h]=1;
	int aa=c.front();
	c.pop_front();
	int bb=c.front();
	c.pop_front();
	c.push_back(aa^bb);
	bi(h+1);
	if(you)
	return;
	b[h]=2;
	c.pop_back();
	c.push_front(bb);
	c.push_front(aa);
	aa=c.back();
	c.pop_back();
	bb=c.back();
	c.pop_back();
	c.push_front(aa^bb);
	bi(h+1);
	c.pop_front();
	c.push_back(bb);
	c.push_back(aa);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
		int cc,t;
		cin>>cc>>t;
		for(int qw=1;qw<=t;qw++){
			you=false;
			cin>>n>>m;
			while(!c.empty())
			c.pop_back();
			for(int i=1;i<=n;i++){
				int ls;
				cin>>ls;
				c.push_back(ls);
			}
			for(int i=1;i<=m;i++)
			cin>>a[i];
			bi(1);
			if(you){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++){
				cout<<b[i]<<' ';
			}
			cout<<endl;
			}
			else
			cout<<"No"<<endl;
		}
}
