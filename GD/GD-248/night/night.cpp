#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int t,n,m,a[255],b[255],fl=0,tot[255];
vector<int> ans;
deque<int> v;
void dfs(int l){
	if(fl)return ;
	if(l==m){
		int id=1;
		for(int i:v){
			if(i!=b[id])return ;
			id++;
		}
		fl=1;
		return ;
	}
	int x;
	x=v.front();
	v.pop_front();
	int y=v.front();
	v.pop_front();
	v.push_back(x^y);
	ans.push_back(1);
	dfs(l-1);
	if(fl)return ;
	ans.pop_back();
	v.pop_back();
	v.push_front(y);
	v.push_front(x);
	x=v.back();
	v.pop_back();
	y=v.back();
	v.pop_back();
	v.push_front(x^y);
	ans.push_back(2);
	dfs(l-1);
	if(fl)return ;
	ans.pop_back();
	v.pop_front();
	v.push_back(y);
	v.push_back(x);
}
bool solve(int x,int y,int p){
	int a=x-1,b=y-x+1,c=n-y;
	int lp=p;
	x=b;y=0;p=0;
	while(x>1||y>1){
		if(p==0){
			y+=x>>1;
			x=x&1;
		}
		else{
			x+=y>>1;
			y=y&1;
		}
		p^=1;
	}
	if(x==1&&y==1){
		return 0;
	}
	if(x)p=lp==1?1:0;
	else p=lp==2?1:0;
	if(p==1){
		if(a==1&&c==0){
			return 0;
		}
		vector<int> as;
		do{
			while(c>1){
				as.push_back(2);
				a++;
				c-=2;
				
			}
			while(a>1){
				as.push_back(1);
				c++;
				a-=2;
			}
		}while(c>1);
		if((a==1&&c==1)||c==0){
			return 0;
		}
		cout<<"Yes\n";
		for(int i:as){
			cout<<i<<" ";
		} 
		x=b;y=0;p=0;
		while(x>1||y>1){
			if(p==0){
				for(int i=1;i<=(x>>1);i++)cout<<"1 "; 
				y+=x>>1;
				x=x&1;
			}
			else{
				for(int i=1;i<=(y>>1);i++)cout<<"2 "; 
				x+=y>>1;
				y=y&1;
			}
			p^=1;
		}
		cout<<'\n';
	}
	else{
		if(a==0&&c==1){
			return 0;
		}
		vector<int> as;
		do{
			while(a>1){
				as.push_back(1);
				c++;
				a-=2;
			}
			while(c>1){
				as.push_back(2);
				a++;
				c-=2;
				
			}
		}while(a>1);
		if((a==1&&c==1)||(a==0)){
			return 0;
		}
		cout<<"Yes\n";
		for(int i:as){
			cout<<i<<" ";
		} 
//				cout<<'\n';
		x=0;y=b;p=1;
		while(x>1||y>1){
			if(p==0){
				for(int i=1;i<=(x>>1);i++)cout<<"1 "; 
				y+=x>>1;
				x=x&1;
			}
			else{
				for(int i=1;i<=(y>>1);i++)cout<<"2 "; 
				x+=y>>1;
				y=y&1;
			}
			p^=1;
		}
		cout<<'\n';
	}
	return 1;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int C;
	cin>>C;
	cin>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
//		if(n==1&&m==1){
//			if(a[1]==b[1]){
//				cout<<"Yes\n\n";
//			}
//			else{
//				cout<<"No\n";
//			}
//			continue;
//		}
		if(n==m){
			int fl=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					fl=0;
					break;
				}
			}
			if(fl){
				cout<<"Yes\n\n";
			}
			else{
				cout<<"No\n";
			}
          continue;
		}
		if(m==1){
			int s=0;
			for(int i=1;i<=n;i++)s^=a[i];
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++){
					cout<<"1 ";
				}
				cout<<'\n';
			}
			else{
				cout<<"No\n";
			}
		}
		else if(m==2){
			tot[0]=0;
			for(int i=1;i<=n;i++){
				tot[i]=tot[i-1]^a[i];
			}
			if(tot[n]!=(b[1]^b[2])){
				cout<<"No\n";
				continue;
			}
			int fl=0,x=0,y=0,p=0;
			for(int l=1;l<=n&&!fl;l++){
				for(int r=l;r<=n;r++){
					if((tot[r]^tot[l-1])==b[1]&&(l!=1||r!=n)&&solve(l,r,1)){
						fl=1;
						break;
					}
					if((tot[r]^tot[l-1])==b[2]&&(l!=1||r!=n)&&solve(l,r,2)){
						fl=1;
						break;
					}
				}
			}
//			cout<<x<<" "<<y<<" "<<(tot[y]^tot[x-1])<<'\n';
			if(!fl){
				cout<<"No\n";
				continue;
			}
		}
		else if(C>=1&&C<=2){
			v.clear();
			ans.clear();
			for(int i=1;i<=n;i++){
				v.push_back(a[i]);
			}
			fl=0;
			dfs(v.size());
			if(fl){
				cout<<"Yes\n";
				for(int i:ans){
					cout<<i<<" ";
				}
				cout<<'\n';
			}
			else{
				cout<<"No\n";
			}
		} 
		else{
			cout<<"No\n";
		}
	}
	return 0;
} 
/*
4 1
6 2
1 2 3 4 5 6
3 4

D:\GD-248\night\checker.exe C:\Users\ZSJZ\night3.in C:\Users\ZSJZ\night.out
*/
