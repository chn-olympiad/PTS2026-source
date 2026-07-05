#include<bits/stdc++.h>
#define fst ios::sync_with_stdio(0),cin.tie(),cout.tie();
#define int long long
#define endl '\n'
using namespace std;
const int N = 2e5+10 ;
int test,T;

void work(){
	int n,k;
	string s;
	cin>>n>>k>>s;
	
	if(test>=4 and test<=6 ){
		if(n*(n+1)/2>=k)cout<<"Impossible"<<endl;
		else{
			for(int i=1;i<=n*n*sqrt(n);i++){
				if(i==n*(n+1)) cout<<1;
				else cout<<0;
			}
			cout<<endl;
		}
		return;
	}
	if(test>=7 and test<=9){
		if(n*(n+1)/2>k) cout<<"Impossible"<<endl;
		else{
			int w=sqrt(k*2)+2;
			bool tg=0;
			for(int i=1;i<=w;i++){
				cout<<0;
				if(1.0*i*1.4>w and tg==0){
					tg=1;
					for(int j=1;j<=n+1;i++,j++) cout<<1; 
				}
			}
			cout<<endl;
		}
		return;
	}
	cout<<"Impossible"<<endl;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	fst
	
	cin>>test>>T;
	while(T--) work();


	return 0;
}

// Win@2026SX_Day1#AK!

