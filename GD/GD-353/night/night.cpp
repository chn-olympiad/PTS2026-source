#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=259;
int c,T,n,m,a[N],b[N];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld %lld",&c,&T);
	while(T--){
		scanf("%lld %lld",&n,&m);
		for(int i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(int i=1;i<=m;i++) scanf("%lld",&b[i]);
		if(m==1){
			int num=0;
			for(int i=1;i<=n;i++) num^=a[i];
			if(num==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		if(n<=16&&m<=16){
			bool chk=0;
			for(int i=0;i<=(1ll<<(n-m+1));i++){
				int x=i;
				string s="";
				for(int j=1;j<=n-m;j++){
					if(x&1) s+="1";
					else s+="2";
					x>>=1;
				}
				deque<int>dq;
				for(int j=1;j<=n;j++) dq.push_front(a[j]);
				for(int j=0;j<n-m;j++){
					if(s[j]=='1'){
						int x1=dq.front();
						dq.pop_front();
						int x2=dq.front();
						dq.pop_front();
						dq.push_back(x1^x2);
					}
					else{
						int x1=dq.back();
						dq.pop_back();
						int x2=dq.back();
						dq.pop_back();
						dq.push_front(x1^x2);
					}
				}
				bool flg=1;
				for(int j=1;j<=m;j++){
					int x=dq.front();
					dq.pop_front();
					if(x!=b[j]) flg=0;
				}
				if(flg){
					chk=1;
					cout<<"Yes\n";
					for(int j=0;j<n-m;j++) cout<<s[j]<<" ";
					cout<<"\n";
					break;
				}
			}
			if(!chk) cout<<"No\n";
		}
	}
	return 0;
}
