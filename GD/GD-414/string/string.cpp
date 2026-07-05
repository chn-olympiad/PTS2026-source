#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 3010;
int c,T,n,k,a[N],num[N];
string st;
bool eq(int l1,int r1,int l2,int r2){
	if(r1-l1!=r2-l2) return false;
	for(int i=l1;i<=r1;i++){
		if(a[i]!=num[l2+i-l1]) return false;
	}
	return true;
}
bool check(int len){
	bool tag=0;
	for(int i=1;i+n-1<=len;i++){
		tag|=eq(1,n,i,i+n-1);
	}
	if(!tag) return false;
	bool flag=0;
	int cnt=0;
	//for(int i=1;i<=len;i++) cout<<num[i];
	//cout<<'\n';
	for(int i=1;i<=len;i++){
		flag=0;
		for(int j=i;j<=len;j++){
			if(j-i+1<=n && !flag && num[j]>=a[j-i+1]){
				if(num[j]>a[j-i+1]) break;
				else if(j-i+1==n) break;
				else cnt++;
			}else{
				flag=1;
				cnt++;
			}
			//cout<<i<<' '<<cnt<<'\n';
			if(cnt>k) return false;
		}
	}
	return (bool)(cnt==k);
}
bool dfs(int u,int len){
	if(u>len){
		return check(len);
	}
	num[u]=0;
	bool t;
	t=dfs(u+1,len);
	if(t) return t;
	else{
		num[u]=1;
		return dfs(u+1,len);
	}
	return 0;
}
inline void solveA(){
	for(int i=n;i<=15;i++){
		bool b=dfs(1,i);
		if(b){
			for(int j=1;j<=i;j++) cout<<num[j];
			cout<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
	return;
}
inline void solveB(){
	k-=(((1+n)*n/2)-1);
	if(k<0){
		cout<<"Impossible\n";
		return;
	}
	//cout<<k<<'\n';
	int r=k%(n-1),i=n+1,tmp=n;
	for(;r;i++){
		if(r>=min(n-1,tmp+1)){
			r-=min(n-1,tmp+1);
			//cout<<i<<' '<<k<<'\n';
			a[i]=0;
			tmp++;
		}else{
			a[i]=1;
			tmp=0;
		}
	}
	k-=r;
	for(;k;i++){
		if(k>=min(n-1,tmp+1)){
			k-=min(n-1,tmp+1);
			//cout<<i<<' '<<k<<'\n';
			a[i]=0;
			tmp++;
		}else{
			a[i]=1;
			tmp=0;
		}
	}
	for(int j=1;j<=i;j++) cout<<a[j];
	cout<<'\n';
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>st;
		for(int i=0;i<n;i++){
			a[i+1]=st[i]-'0';
		}
		if(c<=3){
			solveA();
		}else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}




/*
我的天哪是串串构造题
接下来 跳题很有用 

怎么T3也是构造我去了

哇四个性质吗 那没得睡觉了 
*/
