#include<bits/stdc++.h>
using namespace std;
int a[15];
int minn=1e9;
int n,k;
int ans[3005];
string s;
void dfs(int x){
	if(x>=minn)return;
	if(x>=n){
		bool f=0;
		for(int i=1;i<=x-n+1;++i){
			bool flag=0;
			for(int j=i;j<=i+n-1;++j){
				if(s[j-i+1]!=a[j]+'0'){
					flag=1;
					break;
				}
			}
			if(!flag){
				f=1;
				break;
			}
		}
		if(f){
			int cnt=0;
			for(int i=1;i<=x;++i){
				bool limit=1;
				for(int j=i;j<=x;++j){
					if(j-i+1>n&&limit)break;
					if(!limit){
						++cnt;
					}
					else if(s[j-i+1]==a[j]+'0'){
						if(j-i+1!=n)
						cnt++;
						else break;
						continue;
					}
					else if(s[j-i+1]<a[j]+'0'){
						break;
					}
					else{
						limit=0;
						cnt++;
					}
				}
			}
			if(cnt==k){
				for(int i=1;i<=x;++i)ans[i]=a[i];
				minn=x;
				return;
			}
		}
	} 
	if(x>minn||x>15)return;
	a[x+1]=0;
	dfs(x+1);
	a[x+1]=1;
	dfs(x+1);
}
int an[205];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		minn=1e9;
		
		cin>>s;
		
		if(c>=3){
			s=" "+s;
			dfs(0);
			if(minn==1e9)cout<<"Impossible"<<endl;
			else{
				for(int i=1;i<=minn;++i)cout<<ans[i];
				cout<<endl;
			}
		}
		else if(c<=6){
			if(n*(n+1)/2-1>k)cout<<"Impossible"<<endl;
			else{
				cout<<s;
				k-=n*(n+1)/2-1;
				while(k>=n-1){
					k-=n-1;
					cout<<0;
				}
				while(k){
					cout<<1;
					int cnt=0;
					for(int i=1;i;++i){
						cnt+=i;
						if(cnt>k){
							cnt-=i;
							break;
						}
						cout<<0;
					}
					k-=cnt;
				}
				cout<<endl;
			}
		}
		
	}
	return 0;
}

