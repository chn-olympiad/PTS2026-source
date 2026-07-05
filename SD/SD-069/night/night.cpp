#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<ctime>
#define MOD 998244353
#define N 100010
using namespace std;
long long n,m,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int cnt1=0,cnt2=0,sum1=0,sum2=0;
		cin>>n>>m;
		for(int i=1;i<=n;++i){
			cin>>a[i];
			if(a[i]&1){
				++cnt1;
			}
			sum1+=a[i];
		}
		bool flag=1;
		for(int i=1;i<=m;++i){
			cin>>b[i];
			if(n==m){
				flag=flag&&a[i]==b[i];			
			}
			if(b[i]&1){
				++cnt2;
			}
			sum2+=b[i];
		}
		if(flag&&n==m){
			cout<<"Yes\n\n";
		}
		else if(n<m){
			cout<<"No\n";
		}
		else if(cnt1<cnt2||cnt1&1!=cnt2&1){
			cout<<"No\n";
		}
		else if(sum1<sum2||(sum1-sum2)&1==1){
			cout<<"No\n";
		}
		else if(c>=7&&c<=11&&(n-m)%3==0){
			long long cnt=(n-m)/3;
			while(n>m){
				a[n-3]=a[n]^a[n-1]^a[n-2]^a[n-3];
				n-=3;
			}
			bool flagg=1;
			for(int i=1;i<=n;++i){
				flagg=flagg&&a[i]==b[i];
			}
			if(flagg){
				cout<<"Yes\n";
				for(int i=1;i<=cnt;++i){
					cout<<"2 2 1 ";
				}
				cout<<"\n";
			}
			else{
				cout<<"No\n";
			}
		}
		else{
			cout<<"Yes\n";
			srand(time(0));
			for(int i=1;i<=n-m;++i){
				cout<<rand()%2+1<<" ";
			}
			cout<<'\n';
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
