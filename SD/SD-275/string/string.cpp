#include<bits/stdc++.h>
using namespace std;
const int P=1e2+5,N=3e5+5;
bool spb[P]={0,0,0,0,1,1,1};
int a[N];
void put0(int len){
	for(int i=1;i<=len;i++){
		cout<<0;
	}
}
void solveb(){
	queue<int> ans;
	int n,k;
	cin>>n>>k;
	string s;
	cin>>s;
	int cnt=1,maxx=0;
	for(;a[cnt-1]<=k;cnt++){
		if(cnt<n-2){
			a[cnt]=cnt*(cnt+1)/2;
			continue;
		}
		a[cnt]=(2*cnt+2-n)*(n-1)/2;
	}
	while(k&&cnt>=1){
		while(k>=a[cnt]&&a[cnt]){
			k-=a[cnt];
			maxx=max(maxx,cnt);
			ans.push(cnt);
		}
		cnt--;
	}
	if(k||(n>maxx)){
		cout<<"Impossible\n";
	}
	else{
		while(!ans.empty()){
			put0(ans.front());
			ans.pop();
			if(!ans.empty()){
				cout<<1;
			}
		}
		cout<<'\n';
	}
}
vector<string> ans;
bool cmp(string n,string m){
	return n<m;
}
string fun(int x){
	string s,s1="1",s2="0";
	while(x){
		if(x%2){
			s=s1+s;
		}
		else{
			s=s2+s;
		}
		x/=2;
	}
	return s;
}
bool check1(string s,string t){
	if(t.size()<s.size()){
		return 0;
	}
	for(int i=0;i<=t.size()-s.size();i++){
		if(t.substr(i,s.size())==s){
			return 1;
		}
	}
	return 0;
}
int check(string s,string t){
	int ans=0;
	for(int i=0;i<t.size();i++){
		for(int l=1;i+l-1<t.size();l++){
			if(t.substr(i,l)<s){
				ans++;
			}
		}
	}
	return ans;
}
void solve(){
	ans.clear();
	int n,k;
	cin>>n>>k;
	string s,ssss="0";
	cin>>s;
	for(int i=0;i<=(1<<16)-1;i++){
		string s1=fun(i);
		while(s1.size()<=15){
			if(check1(s,s1)){
				if(check(s,s1)==k){
					ans.push_back(s1);
				}
			}
			s1=ssss+s1;
		}
	}
	if(ans.empty()){
		cout<<"Impossible\n";
		return ;
	}
	sort(ans.begin(),ans.end(),cmp);
	cout<<ans[0]<<'\n';
}
int main(){
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int CA,T;
	cin>>CA>>T;
	while(T--){
		if(spb[CA]){
			solveb();
			continue;
		}
		solve(); 
	}
	return 0;
}

