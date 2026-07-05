#include<bits/stdc++.h>
#define ll long long
#define INF 0x3f3f3f3f
#define LINF 0x3f3f3f3f3f3f3f3f
using namespace std;
constexpr int N=1e6+9,mod=998244353;
inline int read(){
	register int x=0,f=1;register char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
}
int n,num,a[N];
int c,T,len,ii;
bitset<20> it;
string s;
bitset<N> vis;
bool check(int l,int r){
	for(int i=1;i<=min(r-l+1,n);i++){
		if(vis[i]==1&&it[l+i-1]==0){
			return 1;
		}
		if(vis[i]==0&&it[l+i-1]==1){
			return 0;
		}
	}
	if(r-l+1<n) return 1;
	return 0;
}
int ans;
bitset<20> res;
void dfs(int len){
//	cout<<len<<"\n";
	if(len>15) return ;
	it[len+1]=0;
	dfs(len+1);
	it[len+1]=1;
	dfs(len+1);
	if(len>=n){
//		if(len>4) return;
		bool flag=0;
		for(int j=1;j+n-1<=len;j++){
			bool o=1;
			for(int k=1;k<=n;k++){
				if(vis[k]!=it[j+k-1]){
					o=0;
				}
			}
			if(o){
				flag=1;
				break;
			}
		}
		if(!flag) return;
		int cnt=0;
		for(int j=1;j<=len;j++){
			for(int k=j;k<=len;k++){
				if(check(j,k)){
					cnt++;
					if(cnt>num) break;
				}
			}
			if(cnt>num){
				break;
			}
		}
		if(cnt==num){
			if(len<ans){
				ans=len;
				res=it;
			}
//			for(int j=1;j<=len;j++){
//				cout<<it[j];
//			}
//			cout<<"\n";	
		}
//		for(int j=1;j<=len;j++){
//			cout<<it[j];
//		}
//		cout<<"\n";
	}
}
inline int f(int p){
	if(p<n){
		return p*(p+1)/2;
	}
	return (p*(n-1)-(n-2)*(n-1)/2);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>T;
	if(c==4||c==5||c==6){
		/*
		(len*(n-1)-(n-2)*(n-1)/2)
		*/ 
		while(T--){
			cin>>n>>num;
			cin>>s;
			
			if(f(n)>num){
				cout<<"Impossible\n";
				continue;
			}
			
			int sg=num;
			int mini=0,minn=INF;
			for(int ex=0;ex<=20;ex++){
				bool o=1;
				num=sg;
				int anss=0;
				while(num){
					int p=0;
					while(f(p)<=num){
						p++;
					}
					p--;
					if(o){
						p-=ex;
						o=0;
					}
//					for(int i=1;i<=p;i++){
//						cout<<0;
//					}
					num-=f(p);
//					cout<<p<<" "<<f(p)<<"\n";
					anss+=p;
					if(num){
						anss++;
//						cout<<1;
					}
				}
				if(anss<minn){
					minn=anss;
					mini=ex;
				}
			}
			bool o=1;
			num=sg;
			while(num){
				int p=0;
				while(f(p)<=num){
					p++;
				}
				p--;
				if(o){
					p-=mini;
					o=0;
				}
				for(int i=1;i<=p;i++){
					cout<<0;
				}
				num-=f(p);
				if(num){
					cout<<1;
				}
			}
			cout<<'\n';
		}
		return 0;
	}
	while(T--){
		cin>>n>>num;
		cin>>s;
		s=" "+s;
		for(int i=1;i<=n;i++){
			vis[i]=s[i]-'0';
		}
		ans=INF;
		dfs(0);
		if(ans==INF){
			cout<<"Impossible\n";
		}else{
			for(int i=1;i<=ans;i++){
				cout<<res[i];
			}
			cout<<"\n";
		}
	}
	
	return 0;
}
/*
0101

101

0
1
0
1
010
01
01
10
0101

0 1
3 9
101

0101

4 1
7 2000
0000000

00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010

4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


*/
