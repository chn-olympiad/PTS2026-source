#include<bits/stdc++.h>
using namespace std;
int c;
vector<int>d[100005];
int n,m,r;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
 		cin>>u>>v;
		d[u].push_back(v);
		d[v].push_back(u);
	}
	if(c==1){
		int xrt;
		for(int i=1;i<=n;i++){
			if(d[i].size()>1){
				xrt=i;
				break;
			}
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				cout<<min(r,1)<<endl;
				continue;
			}
			if(s==xrt){
				if(!ox){
					if(!oy){
						cout<<max(min(r,2)-1,0)<<endl;
						continue;
					}
					if(oy){
						cout<<min(r,2)<<endl;
						continue;
					}	
				}else{
					if(!oy){
 						cout<<min(r,2)<<endl;	
						continue;
					}
					if(oy){
						cout<<min(r,2)*2<<endl;
						continue;
					}
				}
			}else{
				if(!ox){
					if(t==xrt){
						if(!oy){
 							cout<<max(min(r,2)-1,0)<<endl;
							continue;
						}
						if(oy){
							cout<<min(r,2)<<endl;
							continue;
						}
					}else{
						if(!oy){
							cout<<max(min(r,3)-2,0)<<endl;
							continue;
						}
						if(oy){	
							cout<<min(r,3)<<endl;
							continue;
						}
					}
				}else{
					if(t==xrt){
						if(!oy){
							cout<<min(r,2)<<endl;
							continue;
						}
						if(oy){
							cout<<min(r,2)*2<<endl;
							continue;
						}
					}else{
						if(!oy){
							cout<<min(r,3)<<endl;
							continue;
						}
						if(oy){
							cout<<min(r,3)*3<<endl;
							continue;
						}
					}
				}
			}
		}	
	}
	return 0;
}
