#include<iostream>
#include<vector>
using namespace std;
int n,m,tc,sr1,sr2,t1rt,x,y,sr3,d;
vector<int> b[100010];
int cz(int x,int y,int z){
	if(x==y)
		return z==n;
	if(x==t1rt)
		return z>=n-1;
	return 1;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>tc>>n;
	if(1 || tc==1){
		for(int i=1;i<n;i++){
			cin>>sr1>>sr2;
			b[sr1].push_back(sr2);
			b[sr2].push_back(sr1);
		}
		for(int i=1;i<=n;i++)
			if(b[i].size()==n-1)
				t1rt=i;
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>x>>y>>sr1>>sr2>>sr3;
			d=0;
			if(sr1==1 && sr2==1){
				for(auto j1:{x,y,t1rt})
					for(auto j2:{x,y,t1rt})
						d+=cz(j1,j2,sr3);
			}
			else if(sr1==1){
				for(auto j1:{x,y,t1rt})
					d+=cz(j1,y,sr3);
			}
			else if(sr2==1){
				for(auto j2:{x,y,t1rt})
					d+=cz(x,j2,sr3);
			}
			else
				d+=cz(x,y,sr3);
			cout<<d<<'\n'; 
		}
	}
	return 0;
}
