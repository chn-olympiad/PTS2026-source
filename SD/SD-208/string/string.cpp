#include<bits/stdc++.h>
using namespace std;
#define int long long
int a[10005];
string s;
int check(int x){
	int ans=0;
	stack<char> ss;
	while(x){
		ss.push(x%2);
		x>>=1;
	}
	ss.pop();
	int n=0;
	while(ss.size()){
		a[++n]=ss.top();
		ss.pop();
	}
//	if(n==0) a[++n]=0;
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			if(a[j]>a[j-i+1]) break;
			if(a[j]<a[j-i+1]){
				ans+=n-j+1;
				break;
			}
			ans++;
		}
	}
	return ans-1;
}
int n,k,sl,sr,ans=30;
char as[10005];
int flag;
int l,r,c,t;
void bfs(int sx){
	queue<pair<int,int>> q;
	q.push({sx,check(sx)});
	while(q.size()){
		int x=q.front().first,sum=q.front().second;
		q.pop();
		int xx=x;
		stack<char> ss;
		while(xx){
			ss.push(xx%2);
			xx>>=1;
		}
		ss.pop();
		int m=0;
		while(ss.size()){
			a[++m]=ss.top();
			ss.pop();
		}
		if(m>15) continue;
		int summ=0;
		a[0]=0;
		for(int i=0;i<=m;i++){
			if(i+1>s.size()) break;
			if(a[i]<s[i]-'0'){
				summ+=m-i+1;
				break;
			}
			else if(a[i]>s[i]-'0') break;
			else if(i+1<s.size()) summ++;
		}
		if(summ+sum==k){
			for(int i=0;i<=m;i++) cout<<a[i];
			cout<<"\n";
			flag=1;
			return ;
		}
		if(summ+sum<=k){
			q.push({(2<<m)+x-(1<<m),summ+sum});
		}
		a[0]=1;
		summ=0;
		for(int i=0;i<=m;i++){
			if(i+1>s.size()) break;
			if(a[i]<s[i]-'0'){
				summ+=m-i+1;
				break;
			}
			else if(a[i]>s[i]-'0') break;
			else if(i+1<s.size()) summ++;
		}
		if(summ+sum==k){
			for(int i=0;i<=m;i++) cout<<a[i];
			cout<<"\n";
			flag=1;
			return ;
		}
		if(summ+sum<=k){
			q.push({(3<<m)+x-(1<<m),summ+sum});
		}
		m++;
		a[m]=0;
		summ=0;
		for(int i=1;i<=m;i++){
			for(int j=i;j<=m;j++){
				if(a[j]>s[j-i]-'0') break;
				if(a[j]<s[j-i]-'0') {
					summ++;
					break;
				}
				if(j==m&&j-i+1<s.size()) {
					summ++;
					break;
				}
				if(j-i+1==s.size()) break;
			}
		}
		if(summ+sum==k){
			for(int i=1;i<=m;i++) cout<<a[i];
			cout<<"\n";
			flag=1;
			return ;
		}
		if(summ+sum<=k){
			q.push({x<<1,summ+sum});
		}
		a[m]=1;
		summ=0;
		for(int i=1;i<=m;i++){
			for(int j=i;j<=m;j++){
				if(a[j]>s[j-i]-'0') break;
				if(a[j]<s[j-i]-'0') {
					summ++;
					break;
				}
				if(j==m&&j-i+1<s.size()) summ++;
				if(j-i+1==s.size()) break;
			}
		}
		if(summ+sum==k){
			for(int i=1;i<=m;i++) cout<<a[i];
			cout<<"\n";
			flag=1;
			return ;
		}
		if(summ+sum<=k){
			q.push({x<<1|1,summ+sum});
		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(false);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		int sum=1;
		flag=0;
		for(int i=0;i<s.size();i++) {
			sum=sum*2+(s[i]=='1');
		}
		if(sum==2) {
			cout<<"Impossible\n";
			continue;
		}
		bfs(sum);
		if(flag==0) cout<<"Impossible\n";
	}
	return 0;
}

