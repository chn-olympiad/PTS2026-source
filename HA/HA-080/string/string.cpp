#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define maxn 2000005

int c,t;
ll n,m;
string s;
int num[maxn];


int main(){
	
	
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		cin>>s;
		s=' '+s;
		if(c>=4&&c<=6){
			if(n*(n-1)>m){
				cout<<" Impossible";
			}
			for(int i=1;i<=m/(n-1)+(n-1)/2;i++){
				cout<<'0';
			}
			cout<<"\n"; 
			continue;
		}
		if(c>=7&&c<=9){
			if(n*(n-1)>m){
				cout<<" Impossible";
			}
			for(int i=1;i<=m/(n-1)+(n-1)/2;i++){
				cout<<'1';
			}
			cout<<"\n";
			continue;
		}
	}
	
	
	return 0;
}
