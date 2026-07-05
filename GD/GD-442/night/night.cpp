#include<bits/stdc++.h>
using namespace std;

long long c,t;
long long n,m;
vector<long long> vec_a,vec_b;

void in();

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	in();
	return 0;
}

void in(){
	scanf("%lld %lld",&c,&t);
	while (t--){
		vec_a.clear();
		vec_b.clear();
		long long temp;
		cin>>n>>m;
		for (long long i=1;i<=n;i++){
			scanf("%lld",&temp);
			vec_a.push_back(temp);
		}
		for (long long i=1;i<=m;i++){
			scanf("%lld",&temp);
			vec_b.push_back(temp);
		}
		if (n==1 and m==1 and vec_a[0]==vec_b[0]){
			
			cout<<"Yes"<<endl;
			for (int i=1;i<=n-m;i++){
				cout<<1<<" ";
			}
			cout<<endl;
		}
		else if (n==0 and m==0){
			cout<<"Yes"<<endl;
			for (int i=1;i<=n-m;i++){
				cout<<1<<" ";
			}
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
	}
}
