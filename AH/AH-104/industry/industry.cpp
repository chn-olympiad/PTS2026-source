#include<bits/stdc++.h>
using namespace std;
int C,n,m;
int sf[1000000];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C;
	if(C==1){
		cin>>n;
		int rt;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			sf[u]++;
			sf[v]++;
			if(sf[u]>=2){
				rt=u;
			}
			if(sf[v]>=2){
				rt=v;
			}
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				cout<<1<<endl;
			}else if(s==rt&&t!=rt&&ox==0&&oy==0&&r==1){
				cout<<0<<endl;
			}else if(s==rt&&t!=rt&&ox==0&&oy==0&&r>=2){
				cout<<1<<endl;
			}else if(s==rt&&t!=rt&&ox==0&&oy==1&&r==1){
				cout<<1<<endl;
			}else if(s==rt&&t!=rt&&ox==0&&oy==1&&r>=2){
				cout<<2<<endl;
			}else if(s==rt&&t!=rt&&ox==1&&oy==0&&r==1){
				cout<<1<<endl;
			}else if(s==rt&&t!=rt&&ox==1&&oy==0&&r>=2){
				cout<<2<<endl;
			}else if(s==rt&&t!=rt&&ox==1&&oy==1&&r==1){
				cout<<2<<endl;
			}else if(s==rt&&t!=rt&&ox==1&&oy==1&&r>=2){
				cout<<4<<endl;
			}else if(s==rt&&t!=rt&&ox==0&&oy==0&&r>=2){
				cout<<1<<endl;
			}else 
			if(s!=rt&&t==rt&&ox==0&&oy==0&&r==1){
				cout<<0<<endl;
			}else if(s!=rt&&t==rt&&ox==0&&oy==0&&r>=2){
				cout<<1<<endl;
			}else if(s!=rt&&t==rt&&ox==0&&oy==1&&r==1){
				cout<<1<<endl;
			}else if(s!=rt&&t==rt&&ox==0&&oy==1&&r>=2){
				cout<<2<<endl;
			}else if(s!=rt&&t==rt&&ox==1&&oy==0&&r==1){
				cout<<1<<endl;
			}else if(s!=rt&&t==rt&&ox==1&&oy==0&&r>=2){
				cout<<2<<endl;
			}else if(s!=rt&&t==rt&&ox==1&&oy==1&&r==1){
				cout<<2<<endl;
			}else if(s!=rt&&t==rt&&ox==1&&oy==1&&r>=2){
				cout<<4<<endl;
			}else 
			if(s!=rt&&t!=rt&&ox==0&&oy==0&&r==1){
				cout<<0<<endl;
			}else if(s!=rt&&t!=rt&&ox==0&&oy==0&&r==2){
				cout<<0<<endl;
			}else if(s!=rt&&t!=rt&&ox==0&&oy==0&&r>=3){
				cout<<1<<endl;
			}else if(s!=rt&&t!=rt&&ox==0&&oy==1&&r==1){
				cout<<1<<endl;
			}else if(s!=rt&&t!=rt&&ox==0&&oy==1&&r==2){
				cout<<2<<endl;
			}else if(s!=rt&&t!=rt&&ox==0&&oy==1&&r>=3){
				cout<<3<<endl;
			}else if(s!=rt&&t!=rt&&ox==1&&oy==0&&r==1){
				cout<<1<<endl;
			}else if(s!=rt&&t!=rt&&ox==1&&oy==0&&r==2){
				cout<<2<<endl;
			}else if(s!=rt&&t!=rt&&ox==1&&oy==0&&r>=3){
				cout<<3<<endl;
			}else if(s!=rt&&t!=rt&&ox==1&&oy==1&&r==1){
				cout<<3<<endl;
			}else if(s!=rt&&t!=rt&&ox==1&&oy==1&&r==2){
				cout<<7<<endl;
			}else if(s!=rt&&t!=rt&&ox==1&&oy==1&&r>=3){
				cout<<9<<endl;
			}
		}
	}
	return 0;
}
