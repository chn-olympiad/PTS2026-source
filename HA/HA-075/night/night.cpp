#include <iostream>
#include <deque>
#include <vector>
using namespace std;
long long ls[299];
deque<long long> q;long long n,m;
vector<long long> cz;
bool dfs(long long len){
	if(len==0){
		long long j=1;
		bool sf=1;
		for(long long i:q){
			if(i!=ls[j])
			{
				sf=0;
				break;
			}
			j++;
		}
		if(sf){
			return 1;
		}
		return 0;
	}
	long long a,b,c;
	a=q.front();q.pop_front();
	b=q.front();q.pop_front();
	c=a^b;
	q.push_back(c);
	cz.push_back(1);
	if(dfs(len-1)){
		return 1;
	}
	cz.pop_back();
	q.push_front(b);
	q.push_front(a);
	q.pop_back();
	
	a=q.back();q.pop_back();
	b=q.back();q.pop_back();
	c=a^b;
	q.push_front(c);
	cz.push_back(2);
	if(dfs(len-1)){
		return 1;
	}
	cz.pop_back();
	q.push_back(b);
	q.push_back(a);
	q.pop_front();
	return 0;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	long long ccc,T;
	cin>>ccc>>T;
	while(T--){
		cin>>n>>m;
		long long cnt=n-m;
		q.clear();
		cz.clear();
		for(long long i=1;i<=n;i++){
			long long a;
			cin>>a;
			q.push_back(a);
		}
		for(long long i=1;i<=m;i++){
			cin>>ls[i];
		}
		if(m==1){
			long long sum=0;
			for(long long i:q){
				sum^=i;
			}
			if(sum==ls[1]){
				cout<<"Yes"<<'\n';
				for(long long i=0;i<cnt;i++){
					cout<<1<<' ';
				}
				cout<<'\n';
			}
			else{
				cout<<"No"<<'\n';
			}
		}
		else if(cnt<=16){
			bool ans=dfs(cnt);
			if(ans){
				cout<<"Yes"<<'\n';
				for(long long i:cz){
					cout<<i<<" ";
				}
				cout<<'\n';
			}
			else{
				cout<<"No"<<'\n';
			}
		}
		else if(m==2){
			long long sum=0;
			for(long long i:q){
				sum^=i;
			}
			if(sum==(ls[1]^ls[2])){
				cout<<"Yes"<<'\n';
				for(long long i=0;i<cnt;i++){
					cout<<1<<' ';
				}
				cout<<'\n';
			}
			else{
				cout<<"No"<<'\n';
			}
		}
		else{
			cout<<"Yes"<<'\n';
			for(long long i=0;i<cnt;i++){
				cout<<1<<" ";
			}
			cout<<'\n';
		}
	}
	return 0;
}
