#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,m,s,i,j,a[255],b[255];
mt19937 rnd(time(0));
bool check(int x){
	int y,z,i;
	deque<int>q;
	for(i=0;i<n;i++)q.push_back(a[i]);
	for(i=0;i<n-m;i++){
		if(x>>i&1){
			y=q.front();
			q.pop_front();
			z=q.front();
			q.pop_front();
			q.push_back(y^z);
		}else{
			y=q.back();
			q.pop_back();
			z=q.back();
			q.pop_back();
			q.push_front(y^z);
		}
	}
	for(i=0;i<m;i++){
		if(q.front()!=b[i])return 0;
		q.pop_front();
	}
	return 1;
}
void solveC(){
	int y,z,i;
	deque<int>q;
	for(i=0;i<n;i++)q.push_back(a[i]);
	for(i=1;i<=n-m;i++){
		if(i%3){
			y=q.back();
			q.pop_back();
			z=q.back();
			q.pop_back();
			q.push_front(y^z);
		}else{
			y=q.front();
			q.pop_front();
			z=q.front();
			q.pop_front();
			q.push_back(y^z);
		}
	}
	for(i=0;i<m;i++){
		if(q.front()!=b[i]){
			cout<<"No\n";
			return;
		}
		q.pop_front();
	}
	cout<<"Yes\n";
	for(i=1;i<=n-m;i++)cout<<(i%3?2:1)<<' ';
	cout<<'\n';
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(s=i=0;i<n;i++){
			cin>>a[i];
			s^=a[i];
		}
		for(i=0;i<m;i++){
			cin>>b[i];
			s^=b[i];
		}
		if(c==1||c==2){
			for(i=0;i<1<<(n-m);i++){
				if(check(i)){
					cout<<"Yes\n";
					for(j=0;j<n-m;j++){
						if(i>>j&1)cout<<"1 ";
						else cout<<"2 ";
					}
					cout<<'\n';
					goto g;
				}
			}
			cout<<"No\n";
			g:continue;
		}
//		if(c>=12&&c<=16){
//			solveC();
//			continue;
//		}
		if(s)cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(i=n-m;i--;)cout<<rnd()%2+1<<' ';
			cout<<'\n';
		}
	}
	return 0;
}
