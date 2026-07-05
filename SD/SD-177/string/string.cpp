#include<iostream>
#include<algorithm>
#include<vector>
#include<cstring>
#include<queue>
#include<bitset>
#include<string>
using namespace std;
bool bg;
int c,t,n,k;
bitset<201> s;
bool ed;
bool cmp(const bitset<201> &a,int alen,const bitset<201> &b,int blen){
	int len=min(alen,blen);
	for(int i=0;i<len;i++){
		if(a[i]<b[i])return 1;
		if(a[i]>b[i])return 0;
	}
	return alen<blen;
}
bool check(pair<int,int> &p){
	if(p.first<n)return 0;
	bool flg=0;
	for(int i=0;i+n<=p.first;i++){
		if(bitset<201>(((1<<n)-1)&(p.second>>i))==s){
			flg=1;
			break;
		}
	}
	if(!flg)return 0;
	int cnt=0;
	for(int i=0;i<p.first;i++){
		for(int j=i;j<p.first;j++){
			if(cmp(bitset<201>(((1<<(j-i+1))-1)&(p.second>>i)),j-i+1,s,n)){
				cnt++;
			}
		}
	}
//	if(t==1)cout<<p.first<<'\t'<<p.second<<'\t'<<cnt<<'\n';
	return cnt==k;
}
int main(){
//	cout<<abs(&bg-&ed)<<'\n'; 
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		s=0;
		string sss;
		cin>>sss;
		for(int i=0;i<n;i++){
			s[i]=sss[i]-'0';
		}
		bool flg=0;
		queue<pair<int,int>> q;
		q.push({0,0});
		while(q.size()){
			pair<int,int> p=q.front();
			if(check(p)){
				string ss;
				for(int i=0;i<p.first;i++){
					ss+=((p.second>>i)&1)+'0';
				}
				cout<<ss<<'\n';
				flg=1;
				break;
			}
			q.pop();
			if(p.first==15)continue;
			q.push({p.first+1,p.second*2});
			q.push({p.first+1,p.second*2+1});
		}
		if(!flg)cout<<"Impossible\n";
	}
	return 0;
}
//recall
