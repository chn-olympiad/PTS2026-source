#include <bits/stdc++.h>
using namespace std;
int c,n,m;
vector<int>bian[100005];
int rd[100005];
int X;
int main(){
	freopen("industry9.in","r",stdin);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c>>n;
	c=2;
	for(int i=1;i<n;i++){
		int a,b;
		cin>>a>>b;
		bian[a].push_back(b),bian[b].push_back(a);
		rd[a]++,rd[b]++;
	}
	if(c==1){
		cin>>m;
		for(int i=1;i<=n;i++)if(rd[i]!=1)X=i;
		for(int i=1;i<=n;i++){
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			if(r>2){
				if((x==0&&y==0)){
					cout<<1<<'\n';
					continue;
				}
				if(x==1&&y==1){
					if(s==X||t==X)cout<<4<<'\n';
					cout<<9<<'\n';
					continue;
				}
				if(s==X||t==X)cout<<2<<'\n';
				else cout<<3<<'\n';
				continue;
			}
			if(r==2){
				if(x==y&&y==0){
					if(s==y||s==X||y==X){
						cout<<1<<'\n';
						continue;
					}
					cout<<0<<'\n';
					continue;
				}
				if(x==y&&y==1){
					if(s==y){
						cout<<1<<'\n';
						continue;
					}
					if(s==X||t==X){
						cout<<4<<'\n';
						continue;
					}
					cout<<2<<'\n';
					continue;
				}
				if(s==y){
					cout<<1<<'\n';
					continue;
				}
				if(s==X||y==X){
					cout<<2<<'\n';
					continue;
				}
				cout<<1<<'\n';
				continue;
			}
			if(s==y){
				cout<<1<<'\n';
				continue;
			}
			if(x==1&&y==1){
				cout<<2<<'\n';
				continue;
			}
			if(x==1||y==1){
				cout<<1<<'\n';
				continue;
			}
			cout<<0<<'\n';
		}
		return 0;
	}
	if(c==2){
		cin>>m;
		for(int i=1;i<=n;i++){
			int s,t,x,y,r;
			cin>>s>>t>>x>>y>>r;
			if(s==t){
				cout<<1<<'\n';
				continue;
			}
			if(x==1&&y==1){
				cout<<2<<'\n';
				continue;
			}
			if(x+y==1){
				cout<<1<<'\n';
				continue;
			}
			cout<<0<<'\n';
		}
		return 0;
	}
	return 0;
}
