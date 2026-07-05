//SN-0030  xiantieyizhongbinhegaojizhongxue lixinheng 
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e2+10;
const int NK=3e3+10;
int n,K;
int a[N];
deque<int >que;
int checkp(deque<int >que ,int r){
	int cnt=0;
	for(int x:que){
		if(cnt>r) return 1;
		++cnt;
		if(x<a[cnt]) ;
		else if(x==a[cnt]&&cnt<n) ;
		else return 0;
	}
	return 1;
}
int checks(deque<int >que ,int l){
	int cnt=0;
	for(int x:que){
		if(l){
			l--;
			continue;
		}
		++cnt;
		if(x<a[cnt]) ;
		else if(x==a[cnt]&&cnt<n) ;
		else return 0;
	}
	return 1;
}
void solve(){
	cin>>n>>K;
	int flag1=0;
	for(int i=1;i<=n;i++){
		char ch;cin>>ch;
		a[i]=ch-'0';
		que.push_back(a[i]);
		if(a[i]==1) flag1=1;
	}
	if(flag1==0){
		cout<<"Impossible\n";
		return ;
	}
	int num=0;
	for(int i=1;i<=n;i++){
		for(int k=i,j=1;k<=n;k++,j++){
			if(a[k]<a[j]) ++num;
			else if(a[k]==a[j]&&(k-i)!=n) ++num;
			else break;
		}
	}
	queue<pair<deque<int > ,int > >Que;
	Que.push({que,num});
	while(Que.size()){
		deque<int >que=Que.front().first;Que.pop();
		int num=Que.front().second;
		
		int now=num;
		deque<int >nque=que;
		nque.push_front(0);
		for(int i=1;i<=n;i++) now+=checkp(nque,i);
		if(now<K) Que.push({nque,now});
		if(now==K){
			for(int x:nque) cout<<x;
			cout<<'\n';
			return ;
		}
		
		now=num;
		nque=que;
		nque.push_front(1);
		for(int i=1;i<=n;i++) now+=checkp(nque,i);
		if(now<K) Que.push({nque,now});
		if(now==K){
			for(int x:nque) cout<<x;
			cout<<'\n';
			return ;
		}
		
		now=num;
		nque=que;
		nque.push_back(0);
		for(int i=nque.size()-n;i<(int)nque.size();i++) now+=checks(nque,i);
		if(now<K) Que.push({nque,now});
		if(now==K){
			for(int x:nque) cout<<x;
			cout<<'\n';
			return ;
		}
		
		now=num;
		nque=que;
		nque.push_back(1);
		for(int i=nque.size()-n;i<(int)nque.size();i++) now+=checks(nque,i);
		if(now<K) Que.push({nque,now});
		if(now==K){
			for(int x:nque) cout<<x;
			cout<<'\n';
			return ;
		}
	}
}
void Clear(){
	que.clear();
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int Case,T;
	cin>>Case>>T;
	while(T--){
		solve();
		Clear();
	}
	return 0;
}
/*
Impossible

0 1
3 9
101

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100


*/
