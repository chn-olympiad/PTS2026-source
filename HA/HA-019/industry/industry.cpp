#include<bits/stdc++.h>
#define LL long long
using namespace std;
int c,n,a,b,cen=0,m,x,y,r;
vector<int> e[100010];
int main(){
	ios::sync_with_stdio(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>a>>b;
		e[a].push_back(b);
		e[b].push_back(a);
	}
	for(int i=1;i<=n;i++){
		if(e[i].size()==n-1){
			cen=i;
			break;
		}
	}
	cin>>m; 
	for(int i=1;i<=m;i++){
		cin>>a>>b>>x>>y>>r;
		if(a==b){
			cout<<1<<endl;
			continue;
		}
		else{
			if(a==cen||b==cen){
				if(x+y==0){
					if(r==1){
						cout<<0<<endl;
						continue;
					}
					else{
						cout<<1<<endl;
						continue;
					}
				}
				if(x+y==1){
					if(r==1){
						cout<<1<<endl;
						continue;
					}
					else{
						cout<<2<<endl;
						continue;
					}
				}
				if(x+y==2){
					if(r==1){
						cout<<2<<endl;
						continue;
					}
					else{
						cout<<4<<endl;
						continue;
					}
				}
			}
			else{
				if(x+y==0){
					if(r<3){
						cout<<0<<endl;
						continue;
					}
					else{
						cout<<1<<endl;
						continue;
					}
				}
				if(x+y==1){
					if(r==1){
						cout<<1<<endl;
						continue;
					}
					else if(r==2){
						cout<<2<<endl;
						continue;
					}
					else{
						cout<<3<<endl;
						continue;
					}
				}
				if(x+y==2){
					if(r==1){
						cout<<3<<endl;
						continue;
					}
					else if(r==2){
						cout<<7<<endl;
						continue;
					}
					else{
						cout<<9<<endl;
						continue;
					}
				}
			}
		}
	}
	return 0;
}

