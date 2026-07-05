#include<bits/stdc++.h> 
using namespace std;

#define ll long long
#define foru(a,b,c) for(ll a=b;a<=c;a++)
#define endl "\n"

ll n,m,c,t,op[300],a[300],b[300],chk;

void dfs(ll dep,deque<ll>q){
	if(dep==n-m+1){
		if(chk)return;
		foru(i,1,m){
			if(q.front()!=b[i]){
				return;
			}
			q.pop_front();
		}
		cout<<"Yes"<<endl;
		foru(i,1,n-m){
			cout<<op[i]<<" ";
		}
		cout<<endl;
		chk=1;
	}else{
		deque<ll>tmp=q;
		ll x=tmp.front();
		tmp.pop_front();
		ll y=tmp.front();
		tmp.pop_front();
		tmp.push_back(x^y);
		op[dep]=1;
		dfs(dep+1,tmp);
		
		x=q.back();
		q.pop_back();
		y=q.back();
		q.pop_back();
		q.push_front(x^y);
		op[dep]=2;
		dfs(dep+1,q);
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		foru(i,1,n){
			cin>>a[i];
		}
		foru(i,1,m){
			cin>>b[i];
		}
		if(n==m){
			bool ck=1;
			foru(i,1,n){
				if(a[i]!=b[i]){
					ck=0;
					break;
				}
			}
			if(ck){
				cout<<"Yes"<<endl<<endl;
			}else{
				cout<<"No"<<endl;
			}
			continue;
		}
		deque<ll>q;
		foru(i,1,n){
			q.push_back(a[i]);
		}
		chk=0;
		dfs(1,q);
		if(!chk){
			cout<<"No"<<endl;
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
