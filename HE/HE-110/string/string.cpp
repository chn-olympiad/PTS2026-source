#include<bits/stdc++.h>
using namespace std;
constexpr int N=201,Inf=0x3f3f3f3f;
int Id,T,n,k,pl[N],p[N],ans,f[3001];
string s,g[3001];
bool check(int len){
	int ret=0;
	for(int i=1;i<=len-n+1;i++){
		int fl=1;
		for(int j=1;j<=n;j++)
			if(pl[i+j-1]!=s[j]-'0')
				fl=0;
		ret|=fl;
	}
	if(!ret)
		return 0;
	ret=0;
	for(int i=1;i<=len;i++){
		int fl=0;
		for(int j=i,t=1;j<=len;j++,t++){
			if(t<=n){
				if(pl[j]==s[t]-'0');
				else if(pl[j]<s[t]-'0'){
					if(fl==0)
						fl=-1;
				}
				else if(pl[j]>s[t]-'0'){
					if(fl==0)
						fl=1;
				}
			}
			else{
				if(fl==0)
					fl=1;
			}
			if(fl==-1)
				ret++;
			else if(fl==0&&t<n)
				ret++;
		}
	}
	return ret==k;
}
void dfs(int st){
	if(st-1>=n&&check(st-1)){
		if(ans>st-1){
			ans=st-1;
			for(int i=1;i<=ans;i++)
				p[i]=pl[i];
		}
		return;
	}
	if(st>=ans||st>15)
		return;
	pl[st]=0;
	dfs(st+1);
	pl[st]=1;
	dfs(st+1);
	return;
}
void dp(int k,int fl){
	auto getnum=[&](int x)->int{
		if(x<n)
			return x*(x+1)/2;
		return n*(n-1)/2+(n-1)*(x-n+1);
	};
	if(f[k]&&!fl)
		return;
	if(k==0)
		return;
	int l=(fl?n:1),r=10000;
	while(l<r){
		int mid=(l+r+1)>>1;
		if(getnum(mid)<=k)
			l=mid;
		else
			r=mid-1;
	}
	int curmin=Inf,pos=l;
	for(int i=(fl?n:1);i<=l;i++){
		dp(k-getnum(i),0);
		int v=f[k-getnum(i)]+i+1;
		if(v<curmin)
			curmin=v,pos=i;
	}
	f[k]=f[k-getnum(pos)]+pos+1;
	g[k]=g[k-getnum(pos)];
	for(int i=1;i<=pos;i++)
		g[k]+='0';
	g[k]+='1';
	return;
}
void Main(){
	cin>>n>>k>>s;
	s=" "+s;
	ans=Inf;
	if(Id<=3){
		dfs(1);
		if(ans==Inf)
			cout<<"Impossible\n";
		else{
			for(int i=1;i<=ans;i++)
				cout<<p[i];
			cout<<'\n';
		}
		return;
	}
//	string t=s.substr(1,n);
	if(k<n*(n+1)/2-1||n==1){
		cout<<"Impossible\n";
		return;
	}
	memset(f,0,sizeof(f));
	for(int i=0;i<=3000;i++)
		g[i]="";
	string t;
	dp(k,1);
	cout<<g[k].substr(0,g[k].size()-1)<<'\n';
	return;
}
int main(){
	freopen("string.in","r",stdin),
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(nullptr),cout.tie(nullptr);
	for(cin>>Id>>T;T;T--)
		Main();
	return 0;
}
