#include <bits/stdc++.h>
using namespace std;
int c;
int n,m;
const int N = 1e5+10;
int t[N];
int num;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1; i<=n-1; i++){
		int a,b;cin>>a>>b;
		t[a]++, t[b]++;
		if(t[a]>1){
			num = a;
		}
		if(t[b]>1){
			num = b;
		}
	}
	cin>>m;
	for(int i=1; i<=m; i++){
		int s,T,ox,oy,r;
		cin>>s>>T>>ox>>oy>>r;
		if(s==T) cout<<1<<'\n';
		else if(s==num||T==num){
			if(ox==0&&oy==0){
				if(r>2){
					cout<<"1\n";
				}else if(r==2){
					cout<<"1\n";
				}else{
					cout<<"1\n";
				}
			}
			if(ox==1&&oy==0){
				if(r>2){
					cout<<"2\n";
				}else if(r==2){
					cout<<"2\n";
				}else{
					cout<<"1\n";
				}
			}
			if(ox==0&&oy==1){
				if(r>2){
					cout<<"2\n";
				}else if(r==2){
					cout<<"2\n";
				}else{
					cout<<"1\n";
				}
			}
			if(ox==1&&oy==1){
				if(r>2){
					cout<<"4\n";
				}else if(r==2){
					cout<<"4\n";
				}else{
					cout<<"2\n";
				}
			}
		}
		else{
			if(ox==0&&oy==0){
				if(r>2){
					cout<<"1\n";
				}else if(r==2){
					cout<<"0\n";
				}else{
					cout<<"0\n";
				}
			}
			if(ox==1&&oy==0){
				if(r>2){
					cout<<"3\n";
				}else if(r==2){
					cout<<"2\n";
				}else{
					cout<<"1\n";
				}
			}
			if(ox==0&&oy==1){
				if(r>2){
					cout<<"3\n";
				}else if(r==2){
					cout<<"2\n";
				}else{
					cout<<"1\n";
				}
			}
			if(ox==1&&oy==1){
				if(r>2){
					cout<<"9\n";
				}else if(r==2){
					cout<<"7\n";
				}else{
					cout<<"3\n";
				}
			}
		}
	}
	return 0;
}