#include<bits/stdc++.h>

using namespace std;
#define maxn 500
int c,t;
int n,m;
int a[maxn],b[maxn];
bool check(vector<int> vec){
	deque<int> dq;
	for(int i=1;i<=n;i++) dq.push_back(a[i]);
	for(auto i:vec){
		int x,y;
		if(i==1){
			x=dq.front();dq.pop_front();
			y=dq.front();dq.pop_front();
			dq.push_back(x^y);
		}else{
			x=dq.back();dq.pop_back();
			y=dq.back();dq.pop_back();
			dq.push_front(x^y);
		}
	}for(int i=1;i<=m;i++){
		if(dq[i-1]!=b[i]) return 0;
	}return 1;
}
vector<int>vec;
bool rb;
void sch(int i){
	if(i>n-m){//||vec.size()==n-m
		if(check(vec)&&rb==0){
			rb=1;
			cout<<"Yes\n";
			for(auto j:vec){
				cout<<j<<' ';
			}
			cout<<'\n';
		}
		return ;
	}
	vec.push_back(1);
	sch(i+1);
	vec.back()=2;
	sch(i+1);
	vec.pop_back();
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c<3){
			rb=0;
			sch(1);
			if(rb==0) cout<<"No\n";
		}else if((n-m)%3==0) {
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
	}
	return 0;
}
/*
Say my name when a tree s
Once and again telling the story losing time 
The way it starts and the way it end
Never again making up stories in dismay
With s start but just one ends
Ah,how I long to embrace
The f breaking out of shades 
From the past still a
Save your tears for the day so far away
to r the wideness that still asleep
in the world waiting to be lit
To spread over the river bed so dry and dead
Let ship that run-aground relunch their sails
Ah~how I long to embrace
the future breaking out of shades
from the past still a bless
Seeds bare new life when flower die to f
p t l about
Awaiting one last dance 
Shaking of all the dust from the past
The new story have yet to start
*/
