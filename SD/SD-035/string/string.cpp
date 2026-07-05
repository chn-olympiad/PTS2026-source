#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2002;
int c,T,n,k,ok,a[N],L,R,s[N<<3];
int len,ans[N];
string str;
int cmp(int l,int r){
	for(int i=0;i<min(r-l+1,(int)str.size());i++){
		if(str[i]-'0'<s[l+i])return 0;
		if(str[i]-'0'>s[l+i])return 1;
	}
	if(r-l+1<str.size())return 1;
	else return 0;
}
void dfs(int now){
	if(now>k||R-L+1>=len)return;
	if(now==k){
		len=R-L+1,ok=1;
		for(int i=L;i<=R;i++)ans[i-L+1]=s[i];
		return;
	}
	int lst=now;
	
	s[--L]=0;
	for(int i=L;i<=R;i++)now+=cmp(L,i);
	dfs(now);
	now=lst,L++;
	
	s[--L]=1;
	for(int i=L;i<=R;i++)now+=cmp(L,i);
	dfs(now);
	now=lst,L++;
	
	s[++R]=0;
	for(int i=L;i<=R;i++)now+=cmp(i,R);
	dfs(now);
	now=lst,R--;
	
	s[++R]=1;
	for(int i=L;i<=R;i++)now+=cmp(i,R);
	dfs(now);
	now=lst,R--;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	for(int i=1;i<N;i++)a[i]=(n+i+1)*(n+i)/2;
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>str;
		if(str=="0"){cout<<"Impossible\n";continue;}
		if(n<=15){
			ok=0,len=16;
			L=N,R=L+str.size()-1;
			for(int i=0;str[i];i++)s[i+N]=str[i]-'0';
			int now=0;
			for(int l=0;l<str.size();l++){
				for(int r=l;r<str.size();r++){
					now+=cmp(l+N,r+N);
				}
			}
			dfs(now);
			if(ok){for(int i=1;i<=len;i++)cout<<ans[i];cout<<'\n';}
			else cout<<"Impossible\n";
			continue;
		}
//		if(4<=c&&c<=6){
//			ok=0;
////			k-=
//			for(int i=0;(n+i+1)*(n+i)/2-1<=k;i++){
//				if((n+i+1)*(n+i)/2-1==k){
//					ok=1;
//					for(int j=1;j<=n+i;j++)cout<<"0";
//				}
//			}
//			if(!ok)cout<<"Impossible";
//			cout<<'\n';
//			continue;
//		}
	}
	return 0;
}

