#include<iostream>
#include<vector>
using namespace std;
const int N=5e5+10;
int c,s,t,ox,oy,r,n,h[N],e[N],ne[N],m,d[N],x,u,v;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		d[u]++;
		d[v]++;
		if(d[u]==n-1){
			x=u;
		}
		
		if(d[v]==n-1){
			x=v;
		}
	}
	cin>>m;
	while(m--){
			cin>>s>>t>>ox>>oy>>r;
				if(s==t){
					cout<<1<<endl;
				}
				else if(s==x){
					if(ox==1&&oy==1){
						if(r==1)cout<<1<<endl;
						else cout<<4<<endl;
					}
					else if(ox==1&&oy==0){
						if(r==1)cout<<1<<endl;
						else cout<<2<<endl;
					}else if(ox==0&&oy==1){
						if(r==1)cout<<1<<endl;
						else cout<<2<<endl;
					}else{
						if(r==1)cout<<0<<endl;
						else cout<<1<<endl;
					}
				}else{
					if(t==x){
						if(ox==1&&oy==1){
							if(r==1)cout<<1<<endl;
							else cout<<4<<endl;
						}
						else if(ox==0&&oy==1){
							if(r==1)cout<<1<<endl;
							else cout<<2<<endl;
						}
						else if(ox==1&&oy==0){
							if(r==1)cout<<1<<endl;
							else cout<<2<<endl;
						}else{
							if(r==1)cout<<0<<endl;
							else cout<<1<<endl;
						}
					}else{
						if(ox==1&&oy==1){
							if(r==1)cout<<3<<endl;
							else if(r==2)cout<<7<<endl;
							else cout<<9<<endl;
						}
						else if((ox==1&&oy==0)||(ox==0&&oy==1)){
							if(r==1)cout<<1<<endl;
							else if(r==2)cout<<2<<endl;
							else cout<<3<<endl;
						}else{
							if(r>2)cout<<1<<endl;
							else cout<<0<<endl;
						}
					}
				}
	}
	return 0;
}
