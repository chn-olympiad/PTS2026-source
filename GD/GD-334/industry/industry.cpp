#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5;
vector<int>e[N];
int main(){
	freopen("industry8.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	int c,n;
	cin>>c>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}	
	int x;
	for(int i=1;i<=n-1;i++){
		if(e[i].size()==n-1){
			x=i;
			break;
		}
	}
	
	
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0){
			if(s==t){
				if(r==n)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
			if(s==x){
				if(r==1)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
			else if(t==x){
				if(r==n-1)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
			else{
				if(r==1)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
		}
		else if(ox==0){
			if(s==x){
				if(t==x){
					if(r==n)	cout<<1<<'\n';
					else 	cout<<0<<'\n';
				}
				else{
					if(r==n||r==1)	cout<<1<<'\n';
					else	cout<<0<<'\n';
				}
			}
			else{
				if(t==x){
					if(r==n-1||r==n)	cout<<1<<'\n';
					else 	cout<<0<<'\n';
				}
				else{
					if(s==t){
						if(r==n)	cout<<1<<'\n';
						else	cout<<0<<'\n';
					}
					else if(r==1||r==n||r==n-1)	cout<<1<<'\n';
					else	cout<<0<<'\n';
				}
			}
		}
		else if(oy==0){
			if(s==t){
				if(r==n)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
			else if(t==x){
				if(r==n||r==n-1)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
			else if(s==x){
				if(r==n||r==1)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
			else{
				if(r==1)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
		}
		else{
			if(s==t){
				if(r==0)	cout<<1<<'\n';
				else	cout<<0<<'\n';
			}
			else if(s==x||t==x){
				if(r==n)	cout<<2<<'\n';
				else if(r==1||r==n-1)	cout<<1<<'\n';
			}
			else{
				if(r==n)	cout<<3<<'\n';
				else if(r==1)	cout<<4<<'\n';
				if(r==n-1)	cout<<2<<'\n';
			}
		}
	}
	
	return 0;
}
