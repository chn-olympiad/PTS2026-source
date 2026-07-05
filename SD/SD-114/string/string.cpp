#include<bits/stdc++.h>
using namespace std;
const int N=210;
namespace sub_1{
	string s;
	void solve(){
		int n,k;
		scanf("%d%d",&n,&k);
		cin>>s;
		string t;
		for(int i=n;i<=15;i++){
			for(int S=0;S<(1<<15);S++){
				t="";
				for(int j=0;j<i;j++){
					t+=((S>>j)&1)+'0';
				}
				int m=t.size();
				int flag=0;
				for(int j=n-1;j<m;j++){
					int ok=1;
					for(int k=j-n+1;k<=j;k++){
						if(t[k]!=s[k-j+n-1]){
							ok=0;
							break;
						}
					}
					if(ok){
						flag=1;
						break;
					}
				}
				if(!flag){
					continue;
				}
				int cnt=0;
				for(int j=0;j<m;j++){
					int ok=0;
					for(int k=j;k<m;k++){
						if(!ok&&k-j<n&&t[k]!=s[k-j]){
							if(t[k]<s[k-j]){
								ok=-1;
							}else{
								ok=1;
							}
						}
						if(!ok&&k-j>=n){
							ok=1;
						}
						if(!ok&&k-j==n-1&&t[k]==s[k-j]){
							ok=1;
						}
						if(ok<1){
							cnt++;
						}
					}
				}
				if(cnt==k){
					cout<<t<<endl;
					return ;
				}
			}
		}
		printf("Impossible\n");
	}
	void work(int t){
		while(t--){
			solve();
		}
	}
}
namespace sub_2{
	array<int,2> lst;
	int dis[2010];
	void dj(int s,int t){
		priority_queue<array<int,2>> q;
		q.push({0,s});
		
	}
	void solve(){
		int n,k;
		string s;
		scanf("%d%d",&n,&k);
		cin>>s;
		int x=n*(n-1)/2-1+n;
		if(x>k){
			printf("Impossible\n");
			return ;
		}
		if(x==k){
			cout<<s<<endl;
			return ;
		}
		dj(x,k);
		printf("Impossible\n");
	}
	void work(int t){
		while(t--){
			solve();
		}
	}
}
namespace sub_3{
	void work(int t){
		while(t--){
			int n,m;
			scanf("%d%d",&n,&m);
			string s;
			cin>>s;
			cout<<s<<endl;
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	if(c<=3){
		sub_1::work(t);
	}
	if(c>3&&c<=6){
		sub_2::work(t);
	}
	if(c>6){
		sub_3::work(t);
	}
	return 0;
}
