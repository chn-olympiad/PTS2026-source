#include<iostream>

using namespace std;
constexpr int N=205;

namespace Solve1{
	int n,k;
	char ch[N];
	void put(int len,int x){
		for(int i=0;i<len;i++)
			cout<<((x>>i)&1);
		cout<<'\n';
	}bool check(int len,int x){
		int ans=0,f=0;
		for(int L=0;L<len;L++){
			int flag=1,u;
			for(int R=L,i=0;R<len&&i<n;R++,i++){
				u=(x>>R)&1;
				if(u>ch[i]){ ans+=R-L,flag=0; break; }
				if(u<ch[i]){ ans+=len-L,flag=0; break; }
			}
			if(L+n<=len){
				if(flag)ans+=n-1;
				f|=flag;
			}else {
				if(flag)ans+=len-L;
			}
		}
		return (f&&ans==k);
	}void Solve(){
		cin>>n>>k>>ch;
		for(int i=0;i<n;i++)ch[i]-='0';
		for(int len=n;len<=15;len++){
			for(int i=0;i<(1<<len);i++)
				if(check(len,i)){
					put(len,i); return;
				}
		}cout<<"Impossible\n";
	}void work(){
		int T; cin>>T; while(T--)Solve();
		exit(0);
	}
}


signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0); 
	int C; cin>>C;
	if(C<=3)Solve1::work();
	
	
	return 0;
}
