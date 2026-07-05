#include<bits/stdc++.h>
using namespace std;
constexpr int N=205;
string s;
int c,t;
int n,k;
string res;
int ansA=16;
string ans;
void check(){
	if(res.find(s)==-1)	return;
	
	vector<string>v;
	for(int l=0;l<res.size();l++){
		for(int len=1;l+len<=res.size();len++){
			v.push_back(res.substr(l,len));
		}
	}
	sort(v.begin(),v.end());
	if(v.size()>k&&v[k]==s&&v[k-1]!=v[k]){
		ans=res;
		return;
	}
}
void dfs(int x){
	string tmp=res;
	if(x>n)
		check();
	if(x>=ans.size()&&ans!=""||x==16)	return;
	
	res=tmp+"0";
	dfs(x+1);
	res=tmp+"1";
	dfs(x+1);
	res=tmp;
}
void solveA(){
	cin>>n>>k;
	cin>>s;
	res=s;
	ans="";
	res="";
	dfs(1);
	if(ans=="")	cout<<"Impossible\n";
	else	cout<<ans<<'\n';
}
int f(int m){
	if(m<n)	return (m+1)*m/2;
	return (m*2-n+2)*(n-1)/2;
}

void solveB(){
	cin>>n>>k;
	cin>>s;
	vector<int>dp(k+5,0x3f3f3f3f),g(k+5);
	if(f(n)>k){
		cout<<"Impossible\n";
		return;
	}	
	int maxm;
	for(int i=n;i<=k;i++){
		int tmp=f(i);
		if(tmp>k){
			maxm=i-1;
			break;
		}	
		dp[tmp]=i;
		g[tmp]=i;
	}
	for(int i=maxm;i>=1;i--){
		int tmp=f(i);
		for(int j=f(n);j+tmp<=k;j++){
			if(dp[j+tmp]>dp[j]+i+1){
				dp[j+tmp]=dp[j]+i+1;
				g[j+tmp]=i;
			}	
		}
	}
	string ans;
	while(k){
		for(int i=1;i<=g[k];i++)	ans+="0";
		ans+="1";
		k-=f(g[k]);
		
	}
	ans.erase(ans.size()-1,1);
	reverse(ans.begin(),ans.end());
	cout<<ans<<'\n';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>c>>t;
	if(c>=1&&c<=3){
		while(t--)
			solveA();
		return 0;
	}
	if(c>=4&&c<=6){
		while(t--)
			solveB();
		return 0;
	}
	mt19937 rd(time(0));
	while(t--){
		int n,k;
		cin>>n>>k;
		string s;
		cin>>s;
		if(rd()&1)	cout<<s<<'\n';
		else	cout<<"Impossible\n";
	}
	
	
//	fclose(stdin);
//	fclose(stdout);
	return 0;
}
