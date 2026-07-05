#include <bits/stdc++.h>
using namespace std;
const int N = 256;
const int x = 128 + 256;
long long a[N];
long long b[N];
long long c[1052];
long long n,m;
long long cc,t;
pair<string,bool> have_try(string s,int l,int ijkl,int ijkr){
	if(l == n - m){
		for(int i = 1; i <= m; i++){
			if(c[ijkl + i - 1] != b[i]){
				pair<string,bool> asdfghj;
				asdfghj.second = false;
				asdfghj.first = s;
				return asdfghj;
			}
		}
		pair<string,bool> asdfghj;
		asdfghj.second = true;
		asdfghj.first = s;
		return asdfghj;
	}
	string str = s;
	int r1 = c[ijkl],r2 = c[ijkl+1];
	c[ijkr+1] = r1 ^ r2;
	c[ijkl] = -1;
	c[ijkl+1] = -1;
	pair<string,bool> a1 = have_try(s + "1",l+1,ijkl+2,ijkr+1);
	if(a1.second){
		return a1;
	}
	c[ijkl] = r1;
	c[ijkl+1] = r2;
	c[ijkr+1] = -1;
	
	r1 = c[ijkr-1],r2 = c[ijkr];
	c[ijkl-1] = r1^r2;
	c[ijkr] = -1;
	c[ijkr-1] = -1;
	a1 = have_try(s + "2",l+1,ijkl-1,ijkr-2);
	c[ijkr-1] = r1;
	c[ijkr] = r2;
	c[ijkl-1] = -1;
	return a1;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>t;
	while(t--){
		cin>>n>>m;
		
		for(long long i = 1; i <= n; i++){
			cin>>a[i];
			c[i + x] = a[i];
		}
		for(long long i = 1; i <= m; i++){
			cin>>b[i];
		}
		if(n == m){
			bool flag = true;
			for(long long i = 1; i <= n; i++){
				if(a[i] != b[i]){
					cout<<"No"<<endl;
					flag = false;
				}
				
			}
			if(flag){
				cout<<"Yes"<<endl<<endl;
				
			}
			continue;
		}
		if(m == 1){
			long long ans = 0;
			for(long long i = 1; i <= n; i++){
				ans ^= a[i];
			}
			if(ans == b[1]){
				cout<<"Yes"<<endl;
				for(int i = 1; i <= n-m;i++){
					cout<<1<<" ";
				} 
				cout<<endl;
			}else{
				cout<<"No"<<endl;
			}
		}
		else{
			pair<string,bool> ans = have_try("",0,1+x,x+n);
			if(ans.second){
				cout<<"Yes"<<endl;
				for(int i = 0; i < ans.first.size(); i++){
					cout<<ans.first[i]<<" ";
				}
				cout<<endl;
			}else{
				cout<<"No"<<endl;
			}
		}
	}
	return 0;
}
